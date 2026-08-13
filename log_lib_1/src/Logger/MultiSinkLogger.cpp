#include <MultiSinkLogger.hpp>

namespace logger {

MultiSinkLogger::MultiSinkLogger(sink_ptr sink, LogLevel default_level)
	: BaseLogger(default_level)
{
	// if (sink) {
	// 	_sinks.reserve(MAX_SINKS);
	// 	_sinks.push_back(std::move(sink));
	// }
}
} // namespace logger
