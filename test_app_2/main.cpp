#include <SingleSinkLogger.hpp>
#include <MultiSinkLogger.hpp>
#include <FileSink.hpp>

#include <condition_variable>
#include <cstdlib>
#include <iostream>
#include <mutex>
#include <optional>
#include <queue>
#include <string>
#include <thread>

using logger::details::LogLevel;

struct InputMessage {
    std::string text;
    std::optional<LogLevel> level;
};

std::optional<LogLevel> parseLogLevel(const std::string& str)
{
	if (str == "info")
		return LogLevel::Info;

	if (str == "warning")
		return LogLevel::Warning;

	if (str == "error")
		return LogLevel::Error;

	return std::nullopt;
}

int main(int argc, char* argv[])
{
	if (argc != 3 && argc != 4) {
		std::cerr << "Usage:\n"
				<< "  " << argv[0] << " <file1> <default-level>\n"
				<< "  " << argv[0] << " <file1> <file2> <default-level>\n";

		return EXIT_FAILURE;
	}

	std::unique_ptr<logger::BaseLogger> logger_instance;

	if (argc == 3) {
		const std::string file = argv[1];
		const auto level = parseLogLevel(argv[2]);

		if (!level.has_value()) {
			std::cerr << "Invalid log level\n";
			return EXIT_FAILURE;
		}

		logger_instance = logger::SingleSinkLogger::create<logger::sink::FileSink>(
			file,
			level.value()
		);
	}
	else {
		const std::string first_file = argv[1];
		const std::string second_file = argv[2];

		const auto level = parseLogLevel(argv[3]);

		if (!level.has_value()) {
			std::cerr << "Invalid log level\n";
			return EXIT_FAILURE;
		}

		std::vector<logger::BaseLogger::sink_ptr> sinks;

		sinks.push_back(
			std::make_unique<logger::sink::FileSink>(
				first_file,
				level.value()
			)
		);

		sinks.push_back(
			std::make_unique<logger::sink::FileSink>(
				second_file,
				level.value()
			)
		);

		logger_instance = logger::MultiSinkLogger::create(
			level.value(),
			std::move(sinks)
		);
	}

	if (!logger_instance || !logger_instance->isValid()) {
		std::cerr << "Failed to create logger\n";
		return EXIT_FAILURE;
	}

	std::queue<InputMessage> messages;
	std::mutex queue_mutex;
	std::condition_variable queue_cv;

	bool finished = false;

	std::thread worker(
		[&] {
			while (true) {
				InputMessage message;

				{
					std::unique_lock lock(queue_mutex);
					queue_cv.wait(
						lock,
						[&] { return finished || !messages.empty(); }
					);

					if (messages.empty()) {
						if (finished)
							break;

						continue;
					}

					message = std::move(messages.front());
					messages.pop();
				}

				logger_instance->log(message.text, message.level);
			}
		}
	);

	std::cout
		<< "Enter messages.\n"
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

		InputMessage message;

		const std::size_t space_pos = line.find(' ');

		if (space_pos != std::string::npos) {
			const std::string first_word = line.substr(0, space_pos);

			const auto level = parseLogLevel(first_word);

			if (level.has_value()) {
				message.level = level;
				message.text = line.substr(space_pos + 1);
			}
			else {
				message.text = line;
			}
		}
		else {
			message.text = line;
		}

		{
			std::lock_guard lock(queue_mutex);
			messages.push(std::move(message));
		}

		queue_cv.notify_one();
	}

	{
		std::lock_guard lock(queue_mutex);
		finished = true;
	}

	queue_cv.notify_one();

	worker.join();

	return EXIT_SUCCESS;
}
