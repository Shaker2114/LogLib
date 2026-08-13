#pragma once

#include <vector>

#include <BaseLogger.hpp>

namespace logger {

class MultiSinkLogger : public details::BaseLogger {
private:
	std::vector<sink_ptr> _sinks;

public:
	using LogLevel = logger::details::LogLevel;
	// TODO: vector<sink_ptr> instead sink_ptr
	MultiSinkLogger(sink_ptr sink, LogLevel default_level);

	MultiSinkLogger(sink_ptr sink)
		: MultiSinkLogger(std::move(sink), LogLevel::Info) {}

public:
	void log(std::string_view message,
			 std::optional<LogLevel> log_level = std::nullopt) override;

	void add_sink(sink_ptr new_sink);
};

/*
3) auto mfs_logger = logger::LoggerFactory::create<MultiSinkLogger>(
	{
		std::make_unique<sink::FileSink>{"mylogs.txt"},
		std::make_unique<sink::SocketSink>{"localhost", 8080}
	},
	LogLevel::Warning
);

4) auto ssocket_logger = logger::LoggerFactory::create<SingleSinkLogger>("localhost", 8080, LogLevel::Error);
*/
} // namespace logger
