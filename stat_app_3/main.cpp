#include <arpa/inet.h>
#include <cerrno>
#include <netinet/in.h>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>

#include <array>
#include <charconv>
#include <chrono>
#include <cstdint>
#include <csignal>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <optional>
#include <string>
#include <string_view>

namespace {

using Clock = std::chrono::steady_clock;

enum class LogLevel : std::uint8_t {
	Info,
	Warning,
	Error
};

std::optional<LogLevel> parseLogLevel(std::string_view value) {
	while (!value.empty() && value.front() == ' ')
		value.remove_prefix(1);

	while (!value.empty() && value.back() == ' ')
		value.remove_suffix(1);

	if (value == "Info")
		return LogLevel::Info;

	if (value == "Warning")
		return LogLevel::Warning;

	if (value == "Error")
		return LogLevel::Error;

	return std::nullopt;
}

std::optional<std::uint16_t> parsePort(std::string_view value) {
	unsigned int port = 0;

	const auto [ptr, ec] =
		std::from_chars(value.data(), value.data() + value.size(), port);

	if (ec != std::errc{} || ptr != value.data() + value.size() || port == 0 || port > 65535) {
		return std::nullopt;
	}

	return static_cast<std::uint16_t>(port);
}

std::optional<std::size_t> parseNumber(std::string_view value) {
	std::size_t result = 0;

	const auto [ptr, ec] =
		std::from_chars(value.data(), value.data() + value.size(), result);

	if (ec != std::errc{} || ptr != value.data() + value.size() || result == 0) {
		return std::nullopt;
	}

	return result;
}

// DefaultFormatter format:
// [2026-08-16 22:10:15.123] [Warning] My message
struct ParsedMessage {
	LogLevel level;
	std::string message;
};

std::optional<ParsedMessage> parseMessage(std::string_view log) {
	const std::size_t first_end = log.find(']');
	if (first_end == std::string_view::npos)
		return std::nullopt;

	const std::size_t level_begin = log.find('[', first_end + 1);
	if (level_begin == std::string_view::npos)
		return std::nullopt;

	const std::size_t level_end = log.find(']', level_begin + 1);
	if (level_end == std::string_view::npos)
		return std::nullopt;

	const std::string_view level_text = log.substr(level_begin + 1, level_end - level_begin - 1);

	const auto level = parseLogLevel(level_text);

	if (!level.has_value())
		return std::nullopt;

	std::size_t message_begin = level_end + 1;
	while (message_begin < log.size() && log[message_begin] == ' ') {
		++message_begin;
	}

	std::string message(log.substr(message_begin));

	while (!message.empty() && (message.back() == '\n' || message.back() == '\r')) {
		message.pop_back();
	}

	return ParsedMessage{level.value(), std::move(message)};
}

class Statistics {
private:
	std::size_t total_{0};
	std::array<std::size_t, 3> by_level_{};
	std::deque<Clock::time_point> message_times_;
	std::size_t min_length_{0};
	std::size_t max_length_{0};
	std::size_t total_length_{0};
	bool changed_{false};

	static std::size_t levelIndex(LogLevel level) {
		switch (level) {
		case LogLevel::Info:
			return 0;
		case LogLevel::Warning:
			return 1;
		case LogLevel::Error:
			return 2;
		}

		return 0;
	}

public:
	void add(LogLevel level, std::size_t message_length) {
		++total_;
		++by_level_[levelIndex(level)];

		message_times_.push_back(Clock::now());

		total_length_ += message_length;

		if (total_ == 1) {
			min_length_ = message_length;
			max_length_ = message_length;
		}
		else {
			if (message_length < min_length_)
				min_length_ = message_length;

			if (message_length > max_length_)
				max_length_ = message_length;
		}

		changed_ = true;
	}

	void updateLastHour() {
		const auto now = Clock::now();

		const auto hour_ago = now - std::chrono::hours(1);

		bool removed = false;
		while (!message_times_.empty() && message_times_.front() < hour_ago) {
			message_times_.pop_front();
			removed = true;
		}

		if (removed)
			changed_ = true;
	}

	[[nodiscard]]
	bool changed() const noexcept {
		return changed_;
	}

	[[nodiscard]]
	std::size_t total() const noexcept {
		return total_;
	}

	void print() {
		updateLastHour();

		std::cout
			<< "\n===== Statistics =====\n"
			<< "Total messages:   " << total_ << '\n'
			<< "Info:             " << by_level_[0] << '\n'
			<< "Warning:          " << by_level_[1] << '\n'
			<< "Error:            " << by_level_[2] << '\n'
			<< "Last hour:        " << message_times_.size() << '\n';

		if (total_ != 0) {
			const double average = static_cast<double>(total_length_) /
								   static_cast<double>(total_);

			std::cout
				<< "Min length:       " << min_length_ << '\n'
				<< "Max length:       " << max_length_ << '\n'
				<< "Average length:   " << average << '\n';
		}
		else {
			std::cout
				<< "Min length:       0\n"
				<< "Max length:       0\n"
				<< "Average length:   0\n";
		}

		std::cout << "======================\n\n";
		changed_ = false;
	}
};

void printUsage(std::string_view executable) {
	std::cerr
		<< "Usage: " << executable << " <ip> <port> <N> <T>\n\n"
		<< "Example:\n"
		<< "  " << executable << " 0.0.0.0 8080 5 10\n";
}
} // namespace

namespace {

volatile std::sig_atomic_t stop_requested = 0;

void signalHandler(int) {
	stop_requested = 1;
}
} // namespace

int main(int argc, char* argv[]) {
	std::signal(SIGINT, signalHandler);
	std::signal(SIGTERM, signalHandler);

	if (argc != 5) {
		printUsage(argv[0]);
		return EXIT_FAILURE;
	}

	const std::string ip = argv[1];

	const auto port = parsePort(argv[2]);
	const auto print_every_n = parseNumber(argv[3]);
	const auto timeout_seconds = parseNumber(argv[4]);

	if (!port.has_value() || !print_every_n.has_value() || !timeout_seconds.has_value()) {
		std::cerr << "Invalid arguments\n";
		return EXIT_FAILURE;
	}

	const int socket_fd = socket(AF_INET, SOCK_DGRAM, 0);
	if (socket_fd == -1) {
		std::perror("socket");
		return EXIT_FAILURE;
	}

	sockaddr_in address{};
	address.sin_family = AF_INET;
	address.sin_port = htons(port.value());

	if (ip == "localhost") {
		if (inet_pton(AF_INET, "127.0.0.1", &address.sin_addr) != 1) {
			std::cerr << "Invalid IP address\n";
			close(socket_fd);
			return EXIT_FAILURE;
		}
	}
	else if (ip == "0.0.0.0") {
		address.sin_addr.s_addr = htonl(INADDR_ANY);
	}
	else {
		if (inet_pton(AF_INET, ip.data(), &address.sin_addr) != 1) {
			std::cerr << "Invalid IP address\n";
			close(socket_fd);
			return EXIT_FAILURE;
		}
	}

	if (bind(socket_fd, reinterpret_cast<sockaddr*>(&address), sizeof(address)) == -1) {
		std::perror("bind");
		close(socket_fd);
		return EXIT_FAILURE;
	}

	std::cout
		<< "Listening on " << ip << ':' << port.value() << '\n'
		<< "Print statistics every " << print_every_n.value()
		<< " messages or after " << timeout_seconds.value()
		<< " seconds if statistics changed.\n\n";

	Statistics statistics;

	auto last_print = Clock::now();

	while (!stop_requested) {
		const auto now = Clock::now();
		const auto next_print = last_print + std::chrono::seconds(timeout_seconds.value());
		auto remaining = std::chrono::duration_cast<std::chrono::milliseconds>(
			next_print - now
		);

		if (remaining.count() < 0)
			remaining = std::chrono::milliseconds(0);

		pollfd pfd{};
		pfd.fd = socket_fd;
		pfd.events = POLLIN;

		const int poll_result = poll(&pfd, 1, static_cast<int>(remaining.count()));

		if (poll_result == -1) {
			if (errno == EINTR) {
				if (stop_requested)
					break;

				continue;
			}
			std::perror("poll");
			break;
		}

		if (poll_result == 0) {
			statistics.updateLastHour();

			if (statistics.changed())
				statistics.print();

			last_print = Clock::now();
			continue;
		}

		if ((pfd.revents & POLLIN) != 0) {
			std::array<char, 65536> buffer{};
			const ssize_t received = recvfrom(socket_fd, buffer.data(), buffer.size(), 0, nullptr, nullptr);

			if (received <= 0)
				continue;

			const std::string_view received_log(buffer.data(), static_cast<std::size_t>(received));

			std::cout << "Received: " << received_log;

			if (received_log.empty() || received_log.back() != '\n') {
				std::cout << '\n';
			}

			const auto parsed = parseMessage(received_log);
			if (!parsed.has_value()) {
				std::cerr << "Cannot parse received log message\n";
				continue;
			}

			statistics.add(parsed->level, parsed->message.size());

			if (statistics.total() % print_every_n.value() == 0) {
				statistics.print();
				last_print = Clock::now();
			}
		}
	}

	if (stop_requested) {
		std::cout << "\nStop signal received. Shutting down...\n";
	}

	close(socket_fd);
	return EXIT_SUCCESS;
}
