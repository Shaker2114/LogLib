#include <TestFramework.hpp>
#include <TestHelpers.hpp>

#include <FileSink.hpp>

#include <memory>
#include <filesystem>

namespace fs = std::filesystem;

using logger::details::LogLevel;

TEST_CASE(FileSink_CreatesDirectories) {
	const fs::path root = test::makeTestDirectory();
	const fs::path path = root / "nested" / "directory" / "log.txt";

	{
		logger::sink::FileSink sink(path);

		TEST_CHECK(sink.isValid());
		TEST_CHECK(fs::exists(path.parent_path()));
		TEST_CHECK(fs::exists(path));
	}

	std::error_code ec;
	fs::remove_all(root, ec);
}

TEST_CASE(FileSink_Write) {
	const fs::path root = test::makeTestDirectory();
	const fs::path path = root / "filesink_write.log";

	{
		logger::sink::FileSink sink(path, LogLevel::Info, std::make_unique<test::RawFormatter>());

		TEST_CHECK(sink.isValid());

		sink.write(test::makeMessage("first message"));

		TEST_CHECK(sink.isValid());
	}

	TEST_CHECK(test::readFile(path) == "first message\n");

	std::error_code ec;
	fs::remove_all(root, ec);
}

TEST_CASE(FileSink_LevelFiltering) {
	const fs::path root = test::makeTestDirectory();
	const fs::path path = root / "filesink_filter.log";

	{
		logger::sink::FileSink sink(path, LogLevel::Warning, std::make_unique<test::RawFormatter>());

		sink.write(test::makeMessage("info message", LogLevel::Info));

		sink.write(test::makeMessage("warning message", LogLevel::Warning));
	}

	TEST_CHECK(test::readFile(path) == "warning message\n");

	std::error_code ec;
	fs::remove_all(root, ec);
}

TEST_CASE(FileSink_SetLogFile) {
	const fs::path root = test::makeTestDirectory();
	const fs::path first = root / "first.log";
	const fs::path second = root / "second.log";

	{
		logger::sink::FileSink sink(first, LogLevel::Info, std::make_unique<test::RawFormatter>());

		sink.write(test::makeMessage("first"));

		TEST_CHECK(sink.setLogFile(second));

		sink.write(test::makeMessage("second"));
	}

	TEST_CHECK(test::readFile(first) == "first\n");
	TEST_CHECK(test::readFile(second) == "second\n");

	std::error_code ec;
	fs::remove_all(root, ec);
}
