#include <TestFramework.hpp>
#include <TestHelpers.hpp>

#include <LogFormatter.hpp>

#include <string>

using logger::details::LogLevel;
using logger::details::LogMessage;

TEST_CASE(DefaultFormatter_LevelNames) {
	logger::fmt::DefaultFormatter formatter;

	TEST_CHECK(formatter.levelToString(LogLevel::Info) == "Info");
	TEST_CHECK(formatter.levelToString(LogLevel::Warning) == "Warning");
	TEST_CHECK(formatter.levelToString(LogLevel::Error) == "Error");

	TEST_CHECK(formatter.levelToString(static_cast<LogLevel>(255)) == "Unknown");
}

TEST_CASE(DefaultFormatter_MakeFormatMessage) {
	logger::fmt::DefaultFormatter formatter;

	const auto result = formatter.makeFormatString(
		test::makeMessage("Hello formatter", LogLevel::Error)
	);

	TEST_CHECK(!result.empty());
	TEST_CHECK(result.find("Hello formatter") != std::string::npos);
	TEST_CHECK(result.find("Error") != std::string::npos);
	TEST_CHECK(result.back() == '\n');
}
