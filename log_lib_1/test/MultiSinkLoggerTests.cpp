#include <TestFramework.hpp>
#include <TestHelpers.hpp>

#include <MultiSinkLogger.hpp>

#include <FileSink.hpp>

#include <filesystem>
#include <memory>

namespace fs = std::filesystem;

using logger::details::LogLevel;

TEST_CASE(MultiSinkLogger_WritesToMultipleSinks) {
	const fs::path root = test::makeTestDirectory();
	const fs::path all_path = root / "multi_all.log";

	const fs::path errors_path = root / "multi_errors.log";

	std::vector<logger::BaseLogger::sink_ptr> sinks;

	sinks.push_back(std::make_unique<logger::sink::FileSink>(
		all_path,
		LogLevel::Info,
		std::make_unique<test::RawFormatter>())
	);

	sinks.push_back(std::make_unique<logger::sink::FileSink>(
		errors_path,
		LogLevel::Error,
		std::make_unique<test::RawFormatter>())
	);

	{
		auto logger = logger::MultiSinkLogger::create(
			LogLevel::Info,
			std::move(sinks)
		);

		TEST_CHECK(logger != nullptr);
		TEST_CHECK(logger->isValid());

		logger->info("info");
		logger->warning("warning");
		logger->error("error");
	}

	TEST_CHECK(test::readFile(all_path) == "info\nwarning\nerror\n");

	TEST_CHECK(test::readFile(errors_path) == "error\n");

	std::error_code ec;
	fs::remove_all(root, ec);
}

TEST_CASE(MultiSinkLogger_FiltersByLoggerLevel)
{
	const fs::path root = test::makeTestDirectory();
	const fs::path path = root / "logger_level.log";

	std::vector<logger::BaseLogger::sink_ptr> sinks;

	sinks.push_back(
		std::make_unique<logger::sink::FileSink>(
			path,
			LogLevel::Info,
			std::make_unique<test::RawFormatter>()
		)
	);

	{
		auto logger_instance = logger::MultiSinkLogger::create(
			LogLevel::Warning,
			std::move(sinks)
		);

		TEST_CHECK(logger_instance != nullptr);

		logger_instance->info("info");
		logger_instance->warning("warning");
		logger_instance->error("error");
	}

	TEST_CHECK(test::readFile(path) == "warning\nerror\n");

	std::error_code ec;
	fs::remove_all(root, ec);
}
