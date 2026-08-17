#pragma once

#include <string_view>
#include <string>

#include <Details.hpp>

namespace logger::fmt {

using details::LogMessage, details::LogLevel;

/**
 * @class ILogFormatter
 * @brief Интерфейс форматирования лог-сообщений.
 *
 * Позволяет отделить представление сообщения от способа его доставки.
 * Пользователь библиотеки может реализовать собственный форматтер
 * и передать его конкретному Sink.
 */
class ILogFormatter {
public:
	virtual ~ILogFormatter() = default;

	[[nodiscard]]
	virtual std::string makeFormatString(const LogMessage&) const = 0;
};

/**
 * @class DefaultFormatter
 * @brief Стандартный форматтер библиотеки.
 *
 * Формирует сообщения в виде:
 * @code
 * [2026-08-16 12:34:56.123] [Warning] Message text
 * @endcode
 *
 * Для преобразования локального времени используется thread-safe
 * POSIX-функция localtime_r().
 */
class DefaultFormatter : public ILogFormatter {
public:
	[[nodiscard]]
	std::string_view levelToString(LogLevel log_level) const noexcept;

	[[nodiscard]]
	std::string makeFormatString(const LogMessage& msg) const override;
};
} // namespace logger::fmt
