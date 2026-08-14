#pragma once

#include <memory>

#include <LogFormatter.hpp>

namespace logger::sink {

using namespace logger::details;

class BaseSink {
protected:
	LogLevel sink_log_level_;
	std::unique_ptr<fmt::ILogFormatter> formatter_;

public:
	BaseSink()
		: BaseSink(LogLevel::Info, std::make_unique<fmt::DefaultFormatter>()) {}

	explicit BaseSink(LogLevel sink_level)
		: BaseSink(sink_level, std::make_unique<fmt::DefaultFormatter>()) {}

	explicit BaseSink(std::unique_ptr<fmt::ILogFormatter> formatter) noexcept
		: BaseSink(LogLevel::Info, std::move(formatter)) {}

	BaseSink(LogLevel sink_level, std::unique_ptr<fmt::ILogFormatter> formatter) noexcept
		: sink_log_level_(sink_level)
		, formatter_(std::move(formatter)) {}

	virtual ~BaseSink() = default;

	BaseSink(const BaseSink&) = delete;
	BaseSink& operator=(const BaseSink&) = delete;
	// TODO (mb стоит переопределить) Move-only
	BaseSink(BaseSink&&) noexcept = default;
	BaseSink& operator=(BaseSink&&) noexcept = default;

	virtual void write(const LogMessage&) = 0;

	void setLogLevel(LogLevel new_log_level) noexcept {
		sink_log_level_ = new_log_level;
	}

	[[nodiscard]]
	LogLevel getLogLevel() const noexcept {
		return sink_log_level_;
	}
};
} // namespace logger::sink
