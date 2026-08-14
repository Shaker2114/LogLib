#pragma once

#include <string_view>
#include <string>
#include <chrono>

namespace logger::details {

enum class LogLevel : std::uint8_t {
	Info,
	Warning,
	Error
};

struct LogMessage {
	std::string message_;
	LogLevel log_level_;
	std::chrono::system_clock::time_point time_;
};
} // namespace logger::details

namespace logger::fmt {

using details::LogMessage, details::LogLevel;

class ILogFormatter {
public:
	virtual ~ILogFormatter() = default;

	[[nodiscard]]
	virtual std::string makeFormatString(const LogMessage&) const = 0;
};

class DefaultFormatter : public ILogFormatter {
public:
	[[nodiscard]]
	std::string_view levelToString(LogLevel log_level) const noexcept;

	[[nodiscard]]
	std::string makeFormatString(const LogMessage& msg) const override;
};
} // namespace logger::fmt
