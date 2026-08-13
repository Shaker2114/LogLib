#pragma once

#include <chrono>
#include <string>
#include <optional>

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

namespace logger::sink {

using namespace logger::details;

class BaseSink {
protected:
	LogLevel sink_log_level_;

	[[nodiscard]]
	std::string_view levelToString(LogLevel log_level) const noexcept {
		switch(log_level) {
		case LogLevel::Info:
			return "Info";
		case LogLevel::Warning:
			return "Warning";
		case LogLevel::Error:
			return "Error";
		}
	}

public:
	explicit BaseSink(std::optional<LogLevel> sink_level = std::nullopt)
		: sink_log_level_(sink_level.value_or(LogLevel::Info)) {}
	virtual ~BaseSink() = default;

	virtual void write(const LogMessage&) = 0;

	void setLogLevel(LogLevel new_log_level) noexcept {
		sink_log_level_ = new_log_level;
	}

	[[nodiscard]]
	LogLevel getLogLevel() const noexcept {
		return sink_log_level_;
	}
};
} // namespace logger::sink
