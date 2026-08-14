#pragma once

#include <vector>

#include <BaseLogger.hpp>

namespace logger {

class MultiSinkLogger : public BaseLogger {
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

	[[nodiscard]]
	bool isValid() const noexcept override {

	}

	void add_sink(sink_ptr new_sink);
};

/*
3) auto ms_logger = MultiSinkLogger::create(
    LogLevel::Warning, // Дефолтный уровень самого логгера
    {
        std::make_unique<sink::FileSink>("logs/mylogs.log"),
        std::make_unique<sink::FileSink>("logs/mylogs_error.log", LogLevel::Error),
        std::make_unique<sink::SocketSink>("localhost", 0, LogLevel::Warning)
    }
);
*/
} // namespace logger
