#pragma once

#include <memory>
#include <string_view>
#include <optional>
#include <atomic>

#include <Details.hpp>
#include <NonCopyable.hpp>

namespace logger::sink {
class BaseSink;
} // namespace logger::sink

namespace logger {

using details::LogLevel, details::LogMessage;

/**
 * @class BaseLogger
 * @brief Базовый интерфейс логгеров библиотеки.
 *
 * Logger принимает сообщения от пользователя, применяет общий
 * минимальный уровень логирования и передает сообщения одному
 * или нескольким Sink.
 *
 * default_level_ используется:
 * - как минимальный уровень сообщений, принимаемых Logger;
 * - как уровень сообщения по умолчанию, если при вызове log()
 *   уровень явно не указан.
 *
 * Значение default_level_ хранится атомарно и может безопасно
 * изменяться одновременно с логированием.
 *
 * @note Logger владеет своими Sink-объектами через std::unique_ptr.
 *
 * @note Конкретные реализации Logger отвечают за синхронизацию
 * доступа к принадлежащим им Sink.
 *
 * @note Класс является некопируемым и неперемещаемым.
 */
class BaseLogger : private utils::NonCopyable {
protected:
	std::atomic<LogLevel> default_level_;

public:
	using sink_ptr = std::unique_ptr<sink::BaseSink>;

	/**
	 * @brief Создает Logger с уровнем Info по умолчанию.
	 */
	BaseLogger() noexcept
		: default_level_(LogLevel::Info) {}

	/**
	 * @brief Создает Logger с указанным уровнем по умолчанию.
	 *
	 * @param default_level Минимальный уровень Logger и уровень,
	 * используемый для сообщений без явно заданного уровня.
	 */
	explicit BaseLogger(LogLevel default_level) noexcept
		: default_level_(default_level) {}

	virtual ~BaseLogger() = default;

public:
	/**
	 * @brief Проверяет наличие хотя бы одного рабочего destination.
	 *
	 * @return true, если Logger способен выполнять логирование.
	 */
	[[nodiscard]]
	virtual bool isValid() const = 0;

	/**
	 * @brief Записывает лог-сообщение.
	 *
	 * Если log_level не задан, используется текущий default level Logger.
	 * Сообщения с уровнем ниже default level игнорируются.
	 *
	 * Конкретный Logger определяет, в какие Sink будет передано сообщение.
	 *
	 * @param message Текст сообщения.
	 * @param log_level Уровень сообщения или std::nullopt для использования
	 * уровня по умолчанию.
	 */
	virtual void log(std::string_view message,
					 std::optional<LogLevel> log_level = std::nullopt) = 0;

	/**
	 * @brief Записывает сообщение с уровнем Info.
	 */
	void info(std::string_view message) { log(message, LogLevel::Info); }

	/**
	 * @brief Записывает сообщение с уровнем Warning.
	 */
	void warning(std::string_view message) { log(message, LogLevel::Warning); }

	/**
	 * @brief Записывает сообщение с уровнем Error.
	 */
	void error(std::string_view message) { log(message, LogLevel::Error); }

	/**
	 * @brief Изменяет уровень логирования по умолчанию.
	 *
	 * Операция является потокобезопасной.
	 *
	 * @param new_level Новый уровень Logger.
	 */
	void setDefaultLevel(LogLevel new_level) noexcept {
		default_level_.store(new_level);
	}

	/**
	 * @brief Возвращает текущий уровень логирования по умолчанию.
	 *
	 * Операция является потокобезопасной.
	 *
	 * @return Текущий уровень Logger.
	 */
	[[nodiscard]]
	LogLevel getDefaultLevel() const noexcept {
		return default_level_.load();
	}
};
} // namespace logger
