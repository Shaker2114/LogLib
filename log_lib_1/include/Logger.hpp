#pragma once

#include <memory>
#include <string_view>
#include <optional>

#include <FileSink.hpp>
#include <SocketSink.hpp>

namespace Logger {

class Logger {
public:
	Logger(std::unique_ptr<sink::ILogSink> sink, LogLevel default_level);
	Logger(const Logger&) = delete;
	Logger& operator=(const Logger&) = delete;
	Logger(Logger&&) = default;
	Logger& operator=(Logger&&) = default;

	[[nodiscard]] static Logger file(std::string_view filename, LogLevel default_level) {
		return {std::make_unique<sink::FileSink>(filename), default_level};
	}

	[[nodiscard]] static Logger socket(std::string_view ip, std::uint16_t port, LogLevel default_level) {
		return {std::make_unique<sink::SocketSink>(ip, port), default_level};
	}

public:
	void log(std::string_view message, std::optional<LogLevel> log_level = std::nullopt);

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
		_default_level = new_level;
	}

private:
	LogLevel _default_level{LogLevel::Info};
	std::unique_ptr<sink::ILogSink> _sink;
};
} // namespace Logger
