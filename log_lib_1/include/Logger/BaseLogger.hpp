#pragma once

#include <memory>
#include <string_view>
#include <optional>

#include <Details.hpp>
#include <NonCopyable.hpp>

namespace logger::sink {
class BaseSink;
} // namespace logger::sink

namespace logger {

using details::LogLevel, details::LogMessage;

class BaseLogger : private utils::NonCopyable {
protected:
	LogLevel default_level_;

public:
	using sink_ptr = std::unique_ptr<sink::BaseSink>;

	BaseLogger()
		: default_level_(LogLevel::Info) {}

	explicit BaseLogger(LogLevel default_level)
		: default_level_(default_level) {}

	virtual ~BaseLogger() = default;

public:
	[[nodiscard]]
	virtual bool isValid() const noexcept = 0;

	virtual void log(std::string_view message,
					 std::optional<LogLevel> log_level) = 0;

	void info(std::string_view message) { log(message, LogLevel::Info); }
	void warning(std::string_view message) { log(message, LogLevel::Warning); }
	void error(std::string_view message) { log(message, LogLevel::Error); }

	void set_default_level(LogLevel new_level) noexcept {
		default_level_ = new_level;
	}
};
} // namespace logger::details
