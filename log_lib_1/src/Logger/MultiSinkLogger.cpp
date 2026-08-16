#include <algorithm>

#include <MultiSinkLogger.hpp>

namespace logger {

[[nodiscard]]
std::unique_ptr<MultiSinkLogger> MultiSinkLogger::create(
	LogLevel log_level,
	std::vector<sink_ptr> sinks)
{
	if (sinks.size() > MAX_SINKS)
		return nullptr;

	return std::unique_ptr<MultiSinkLogger>(new MultiSinkLogger(log_level, std::move(sinks)));
}

MultiSinkLogger::MultiSinkLogger(LogLevel log_level, std::vector<sink_ptr> sinks)
	: BaseLogger(log_level)
	, sinks_(std::move(sinks))
{
	if (sinks_.capacity() < MAX_SINKS)
		sinks_.reserve(MAX_SINKS);
}

void MultiSinkLogger::log(std::string_view message, std::optional<LogLevel> log_level)
{
	std::lock_guard lg(mtx_);
	LogLevel default_level_copy = default_level_.load();
	LogLevel tmp_level = log_level.value_or(default_level_copy);

	if (tmp_level < default_level_copy || !checkValidity())
		return;

	LogMessage complete_log_msg{
		std::string(message),
		tmp_level,
		std::chrono::system_clock::now()
	};

	std::for_each(sinks_.begin(), sinks_.end(),
		[tmp_level, &complete_log_msg](const sink_ptr& sink){
			if (!sink)
				return;

			if (tmp_level < sink->getLogLevel() || !sink->isValid())
				return;

			sink->write(complete_log_msg);
		}
	);
}

[[nodiscard]]
bool MultiSinkLogger::isValid() const {
	std::lock_guard lg(mtx_);
	return checkValidity();
}

bool MultiSinkLogger::addSink(sink_ptr new_sink) {
	std::lock_guard lg(mtx_);
	if (new_sink != nullptr && sinks_.size() < MAX_SINKS) {
		sinks_.push_back(std::move(new_sink));
		return true;
	}

	return false;
}

[[nodiscard]]
bool MultiSinkLogger::checkValidity() const noexcept {
	if (sinks_.empty())
		return false;

	return std::any_of(sinks_.begin(), sinks_.end(),
		[](const sink_ptr& sink) noexcept {
			if (sink)
				return sink->isValid();

			return false;
		}
	);
}

} // namespace logger
