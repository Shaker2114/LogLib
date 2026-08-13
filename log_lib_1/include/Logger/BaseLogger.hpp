#pragma once

#include <memory>
#include <string_view>
#include <optional>

#include <FileSink.hpp>
#include <SocketSink.hpp>

namespace logger::details {

class BaseLogger {
protected:
	LogLevel default_level_;

public:
	using sink_ptr = std::unique_ptr<sink::BaseSink>;

	explicit BaseLogger(std::optional<LogLevel> default_level)
		: default_level_{default_level.value_or(LogLevel::Info)} {}

	BaseLogger(const BaseLogger&) = delete;
	BaseLogger& operator=(const BaseLogger&) = delete;
	BaseLogger(BaseLogger&&) = delete;
	BaseLogger& operator=(BaseLogger&&) = delete;

	virtual ~BaseLogger() = default;

public:
	virtual void log(std::string_view message,
					 std::optional<LogLevel> log_level) = 0;

	void info(std::string_view message) {
		log(message, LogLevel::Info);
	}
	void warning(std::string_view message) {
		log(message, LogLevel::Warning);
	}
	void error(std::string_view message) {
		log(message, LogLevel::Error);
	}

	void set_default_level(LogLevel new_level) noexcept {
		default_level_ = new_level;
	}

	// перевод LogLevel enum в std::string
};
} // namespace logger::details
