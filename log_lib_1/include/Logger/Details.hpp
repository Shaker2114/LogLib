#pragma once

#include <cstdint>
#include <string>
#include <chrono>

namespace logger::details {

/**
 * @enum LogLevel
 * @brief Уровень важности лог-сообщения.
 *
 * Значения перечисления расположены в порядке возрастания важности,
 * что позволяет сравнивать уровни напрямую.
 */
enum class LogLevel : std::uint8_t {
	Info,
	Warning,
	Error
};

/**
 * @struct LogMessage
 * @brief Полное представление лог-сообщения внутри библиотеки.
 *
 * Содержит текст сообщения, его уровень важности и время получения
 * сообщения логгером.
 */
struct LogMessage {
	std::string message_;
	LogLevel log_level_;
	std::chrono::system_clock::time_point time_;
};
} // namespace logger::details
