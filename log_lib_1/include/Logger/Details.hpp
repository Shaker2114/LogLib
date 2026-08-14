#pragma once

#include <cstdint>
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
