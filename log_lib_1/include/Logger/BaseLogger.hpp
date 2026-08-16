#pragma once

#include <memory>
#include <string_view>
#include <optional>
#include <atomic>

#include <Details.hpp>
#include <NonCopyable.hpp>

namespace logger::sink {
class BaseSink;
} // namespace logger::sink

namespace logger {

using details::LogLevel, details::LogMessage;

class BaseLogger : private utils::NonCopyable {
protected:
	std::atomic<LogLevel> default_level_;

public:
	using sink_ptr = std::unique_ptr<sink::BaseSink>;

	BaseLogger() noexcept
		: default_level_(LogLevel::Info) {}

	explicit BaseLogger(LogLevel default_level) noexcept
		: default_level_(default_level) {}

	virtual ~BaseLogger() = default;

public:
	[[nodiscard]]
	virtual bool isValid() const = 0;

	virtual void log(std::string_view message,
					 std::optional<LogLevel> log_level = std::nullopt) = 0;

	void info(std::string_view message) { log(message, LogLevel::Info); }
	void warning(std::string_view message) { log(message, LogLevel::Warning); }
	void error(std::string_view message) { log(message, LogLevel::Error); }

	void setDefaultLevel(LogLevel new_level) noexcept {
		default_level_.store(new_level);
	}

	[[nodiscard]]
	LogLevel getDefaultLevel() const noexcept {
		return default_level_.load();
	}
};
} // namespace logger
