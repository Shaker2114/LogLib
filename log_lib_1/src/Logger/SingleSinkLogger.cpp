#include <chrono>

#include <SingleSinkLogger.hpp>

namespace logger {

void SingleSinkLogger::log(std::string_view message,
						   std::optional<details::LogLevel> log_level)
{
	LogLevel tmp_level = log_level.value_or(default_level_);

	if (tmp_level < default_level_) {
		return;
	}

	sink_->write(details::LogMessage{
		std::string(message),
		tmp_level,
		std::chrono::system_clock::now()
	});
}
} //namespace logger
