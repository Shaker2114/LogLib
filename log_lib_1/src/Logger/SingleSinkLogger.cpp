#include <SingleSinkLogger.hpp>

namespace logger {

SingleSinkLogger::SingleSinkLogger() noexcept
	: BaseLogger() {}

SingleSinkLogger::SingleSinkLogger(sink_ptr sink) noexcept
	: BaseLogger(sink ? sink->getLogLevel() : LogLevel::Info)
	, sink_(std::move(sink)) {}

void SingleSinkLogger::log(std::string_view message,
						   std::optional<details::LogLevel> log_level)
{
	std::lock_guard lg(mtx_);
	if (!sink_)
		return;

	LogLevel default_level_copy = default_level_.load();
	LogLevel tmp_level = log_level.value_or(default_level_copy);

	if (tmp_level < default_level_copy || !sink_->isValid())
		return;

	sink_->write(LogMessage{
		std::string(message),
		tmp_level,
		std::chrono::system_clock::now()
	});
}

void SingleSinkLogger::setSink(sink_ptr new_sink) {
	std::lock_guard lg(mtx_);
	sink_ = std::move(new_sink);
}

void SingleSinkLogger::setSinkLevel(LogLevel new_sink_level) {
	std::lock_guard lg(mtx_);
	if (sink_)
		sink_->setLogLevel(new_sink_level);
}

[[nodiscard]]
std::optional<LogLevel> SingleSinkLogger::getSinkLevel() const {
	std::lock_guard lg(mtx_);
	if (sink_)
		return sink_->getLogLevel();

	return std::nullopt;
}

[[nodiscard]]
bool SingleSinkLogger::isValid() const {
	std::lock_guard lg(mtx_);
	if (sink_) {
		return sink_->isValid();
	}
	return false;
}
} //namespace logger
