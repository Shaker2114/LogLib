#pragma once

#include <memory>

#include <LogFormatter.hpp>
#include <NonCopyable.hpp>
#include <Details.hpp>

namespace logger::sink {

using details::LogLevel, details::LogMessage;

class BaseSink : private utils::NonCopyable {
protected:
	LogLevel sink_log_level_;
	std::unique_ptr<fmt::ILogFormatter> formatter_;

public:
	BaseSink()
		: BaseSink(LogLevel::Info, std::make_unique<fmt::DefaultFormatter>()) {}

	explicit BaseSink(LogLevel sink_level)
		: BaseSink(sink_level, std::make_unique<fmt::DefaultFormatter>()) {}

	explicit BaseSink(std::unique_ptr<fmt::ILogFormatter> formatter)
		: BaseSink(LogLevel::Info, std::move(formatter)) {}

	BaseSink(LogLevel sink_level, std::unique_ptr<fmt::ILogFormatter> formatter)
		: sink_log_level_(sink_level)
		, formatter_(formatter ? std::move(formatter)
							   : std::make_unique<fmt::DefaultFormatter>()) {}

	virtual ~BaseSink() = default;

	BaseSink(BaseSink&&) noexcept = default;
	BaseSink& operator=(BaseSink&&) noexcept = default;

	virtual void write(const LogMessage&) = 0;

	[[nodiscard]]
	virtual bool isValid() const noexcept = 0;

	void setLogLevel(LogLevel new_log_level) noexcept {
		sink_log_level_ = new_log_level;
	}

	[[nodiscard]]
	LogLevel getLogLevel() const noexcept {
		return sink_log_level_;
	}
};
} // namespace logger::sink
