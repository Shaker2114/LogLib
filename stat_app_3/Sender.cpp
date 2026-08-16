#include <SingleSinkLogger.hpp>
#include <SocketSink.hpp>

#include <charconv>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <string>
#include <string_view>

using logger::details::LogLevel;

std::optional<LogLevel> parseLogLevel(std::string_view value) {
	if (value == "info")
		return LogLevel::Info;

	if (value == "warning")
		return LogLevel::Warning;

	if (value == "error")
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

int main(int argc, char* argv[])
{
	if (argc != 3) {
		std::cerr << "Usage: " << argv[0] << " <ip> <port>\n";
		return EXIT_FAILURE;
	}

	const auto port = parsePort(argv[2]);
	if (!port.has_value()) {
		std::cerr << "Invalid port\n";
		return EXIT_FAILURE;
	}

	auto logger_instance = logger::SingleSinkLogger::create<
		logger::sink::SocketSink>(
			std::string(argv[1]),
			port.value(),
			LogLevel::Info
		);

	if (!logger_instance || !logger_instance->isValid()) {
		std::cerr << "Failed to create socket logger\n";
		return EXIT_FAILURE;
	}

	std::cout
		<< "Sending logs to " << argv[1] << ':' << port.value() << '\n'
		<< "Format:\n"
		<< "  message\n"
		<< "  info message\n"
		<< "  warning message\n"
		<< "  error message\n"
		<< "Type 'exit' to quit.\n\n";

	std::string line;
	while (std::getline(std::cin, line)) {
		if (line == "exit")
			break;

		if (line.empty())
			continue;

		std::optional<LogLevel> level;
		std::string message = line;

		const std::size_t space_pos = line.find(' ');
		if (space_pos != std::string::npos) {
			const std::string_view first_word(line.data(), space_pos);
			const auto parsed_level = parseLogLevel(first_word);

			if (parsed_level.has_value()) {
				level = parsed_level;
				message = line.substr(space_pos + 1);
			}
		}

		logger_instance->log(message, level);
	}

	return EXIT_SUCCESS;
}
