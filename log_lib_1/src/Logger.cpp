#include <Logger.hpp>
#include <chrono>

namespace Logger {

Logger::Logger(std::unique_ptr<sink::ILogSink> sink, LogLevel default_level)
	: _default_level(default_level), _sink(std::move(sink)) {}

void Logger::log(std::string_view message, std::optional<LogLevel> log_level) {
	LogLevel tmp_level = log_level.value_or(_default_level);

	if (tmp_level < _default_level) {
		return;
	}
	// NOLINTNEXTLINE(modernize-use-designated-initializers)
	_sink->write(LogMessage{
		std::string(message),
		tmp_level,
		std::chrono::system_clock::now()
	});
}
} // namespace Logger
