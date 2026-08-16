#pragma once

#include <memory>
#include <vector>
#include <mutex>

#include <BaseLogger.hpp>
#include <BaseSink.hpp>

namespace logger {

class MultiSinkLogger : public BaseLogger {
private:
	std::vector<sink_ptr> sinks_;
	mutable std::mutex mtx_;

	static constexpr std::size_t MAX_SINKS = 16ul;

private:
	MultiSinkLogger(LogLevel log_level, std::vector<sink_ptr> sinks);

	[[nodiscard]]
	bool checkValidity() const noexcept;

public:
	[[nodiscard]]
	static std::unique_ptr<MultiSinkLogger> create(
		LogLevel log_level,
		std::vector<sink_ptr> sinks);

	void log(std::string_view message, std::optional<LogLevel> log_level) override;

	[[nodiscard]]
	bool isValid() const override;

	bool addSink(sink_ptr new_sink);
};
} // namespace logger
