#include <TestFramework.hpp>
#include <TestHelpers.hpp>

#include <SingleSinkLogger.hpp>

#include <FileSink.hpp>

#include <filesystem>
#include <memory>

namespace fs = std::filesystem;

using logger::details::LogLevel;

TEST_CASE(SingleSinkLogger_CreatesWithFileSink) {
	const fs::path root = test::makeTestDirectory();
	const fs::path path = root / "single.log";

	auto logger_instance = logger::SingleSinkLogger::create<
		logger::sink::FileSink>(
			path,
			LogLevel::Warning,
			std::make_unique<test::RawFormatter>()
		);

	TEST_CHECK(logger_instance != nullptr);
	TEST_CHECK(logger_instance->isValid());

	TEST_CHECK(logger_instance->getDefaultLevel() == LogLevel::Warning);

	const auto sink_level = logger_instance->getSinkLevel();

	TEST_CHECK(sink_level.has_value());

	TEST_CHECK(sink_level.value() == LogLevel::Warning);

	std::error_code ec;
	fs::remove_all(root, ec);
}

TEST_CASE(SingleSink_LoggerFiltering) {
	const fs::path root = test::makeTestDirectory();
	const fs::path path = root / "single_filter.log";

	{
		auto logger = logger::SingleSinkLogger::create<logger::sink::FileSink>(
			path,
			LogLevel::Warning,
			std::make_unique<test::RawFormatter>()
		);

		TEST_CHECK(logger != nullptr);

		logger->info("info");
		logger->warning("warning");
		logger->error("error");
	}

	TEST_CHECK(test::readFile(path) == "warning\nerror\n");

	std::error_code ec;
	fs::remove_all(root, ec);
}

TEST_CASE(SingleSinkLogger_ChangeLevels) {
	const fs::path root = test::makeTestDirectory();
	const fs::path path = root / "single_levels.log";

	{
		auto logger = logger::SingleSinkLogger::create<logger::sink::FileSink>(
			path,
			LogLevel::Info,
			std::make_unique<test::RawFormatter>()
		);

		TEST_CHECK(logger != nullptr);

		logger->setDefaultLevel(LogLevel::Warning);
		logger->setSinkLevel(LogLevel::Error);

		logger->info("info");
		logger->warning("warning");
		logger->error("error");
	}

	TEST_CHECK(test::readFile(path) == "error\n");

	std::error_code ec;
	fs::remove_all(root, ec);
}

TEST_CASE(SingleSinkLogger_SetSinkNull)
{
	const fs::path root = test::makeTestDirectory();
	const fs::path path = root / "null_sink.log";

	auto logger_instance = logger::SingleSinkLogger::create<
		logger::sink::FileSink>(
			path,
			LogLevel::Info,
			std::make_unique<test::RawFormatter>()
		);

	TEST_CHECK(logger_instance != nullptr);
	TEST_CHECK(logger_instance->isValid());

	logger_instance->setSink(nullptr);

	TEST_CHECK(!logger_instance->isValid());

	TEST_CHECK(!logger_instance->getSinkLevel().has_value());

	std::error_code ec;
	fs::remove_all(root, ec);
}
