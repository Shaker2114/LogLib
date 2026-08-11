#pragma once

#include <chrono>

namespace Logger {

enum class LogLevel : std::uint8_t {
	Info,
	Warning,
	Error
};

struct LogMessage {
	std::string _message;
	LogLevel _log_level;
	std::chrono::system_clock::time_point _time;
};
} // namespace Logger

namespace Logger::sink {

class ILogSink {
public:
	virtual ~ILogSink() = default;
	virtual void write(const LogMessage&) = 0;
};
} // namespace Logger::sink
