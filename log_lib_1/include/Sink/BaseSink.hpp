#pragma once

#include <memory>

#include <LogFormatter.hpp>
#include <NonCopyable.hpp>
#include <Details.hpp>

namespace logger::sink {

using details::LogLevel, details::LogMessage;

/**
 * @class BaseSink
 * @brief Базовый интерфейс всех destination-ов логирования.
 *
 * Sink отвечает за конечную доставку уже сформированного лог-сообщения:
 * запись в файл, отправку в сокет и другие возможные реализации.
 *
 * Каждый Sink имеет собственный минимальный уровень логирования.
 * Сообщения с уровнем ниже sink_log_level_ должны быть отброшены.
 *
 * Форматирование сообщений делегируется объекту ILogFormatter.
 * Если пользователь не передал собственный formatter, используется
 * DefaultFormatter.
 *
 * @note Sink-объекты не гарантируют самостоятельную потокобезопасность.
 * При использовании через Logger синхронизация операций над Sink
 * обеспечивается самим Logger.
 *
 * @note Класс является некопируемым.
 */
class BaseSink : private utils::NonCopyable {
protected:
	LogLevel sink_log_level_;
	std::unique_ptr<fmt::ILogFormatter> formatter_;

public:
	/**
	 * @brief Создает Sink с уровнем Info и стандартным formatter.
	 */
	BaseSink()
		: BaseSink(LogLevel::Info, std::make_unique<fmt::DefaultFormatter>()) {}

	/**
	 * @brief Создает Sink с указанным минимальным уровнем.
	 *
	 * Для форматирования используется DefaultFormatter.
	 *
	 * @param sink_level Минимальный уровень сообщений,
	 * которые будут обработаны данным Sink.
	 */
	explicit BaseSink(LogLevel sink_level)
		: BaseSink(sink_level, std::make_unique<fmt::DefaultFormatter>()) {}

	/**
	 * @brief Создает Sink с пользовательским formatter.
	 *
	 * Минимальный уровень устанавливается в Info.
	 * Если formatter равен nullptr, будет создан DefaultFormatter.
	 *
	 * @param formatter Пользовательский formatter.
	 */
	explicit BaseSink(std::unique_ptr<fmt::ILogFormatter> formatter)
		: BaseSink(LogLevel::Info, std::move(formatter)) {}

	/**
	 * @brief Создает Sink с указанным уровнем и formatter.
	 *
	 * Если formatter равен nullptr, будет создан DefaultFormatter.
	 *
	 * @param sink_level Минимальный уровень сообщений.
	 * @param formatter Пользовательский formatter.
	 */
	BaseSink(LogLevel sink_level, std::unique_ptr<fmt::ILogFormatter> formatter)
		: sink_log_level_(sink_level)
		, formatter_(formatter ? std::move(formatter)
							   : std::make_unique<fmt::DefaultFormatter>()) {}

	virtual ~BaseSink() = default;

	BaseSink(BaseSink&&) noexcept = default;
	BaseSink& operator=(BaseSink&&) noexcept = default;

	/**
	 * @brief Записывает лог-сообщение в destination конкретного Sink.
	 *
	 * Конкретная реализация определяет способ доставки сообщения.
	 *
	 * @param message Сообщение для записи.
	 */
	virtual void write(const LogMessage&) = 0;

	/**
	 * @brief Проверяет, способен ли Sink в текущем состоянии выполнять запись.
	 *
	 * @return true, если Sink находится в рабочем состоянии,
	 * иначе false.
	 */
	[[nodiscard]]
	virtual bool isValid() const noexcept = 0;

	/**
	 * @brief Изменяет минимальный уровень данного Sink.
	 *
	 * После изменения сообщения с уровнем ниже нового значения
	 * будут игнорироваться.
	 *
	 * @param new_log_level Новый минимальный уровень.
	 */
	void setLogLevel(LogLevel new_log_level) noexcept {
		sink_log_level_ = new_log_level;
	}

	/**
	 * @brief Возвращает минимальный уровень данного Sink.
	 *
	 * @return Текущий минимальный уровень сообщений.
	 */
	[[nodiscard]]
	LogLevel getLogLevel() const noexcept {
		return sink_log_level_;
	}
};
} // namespace logger::sink
