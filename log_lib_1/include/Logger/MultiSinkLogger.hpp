#pragma once

#include <memory>
#include <vector>
#include <mutex>

#include <BaseLogger.hpp>
#include <BaseSink.hpp>

namespace logger {

/**
 * @class MultiSinkLogger
 * @brief Logger, выполняющий запись одновременно в несколько Sink.
 *
 * Позволяет одному лог-сообщению быть отправленным в несколько независимых
 * destination-ов, например одновременно в файл и UDP-сокет.
 *
 * Каждый Sink имеет собственный минимальный уровень логирования,
 * поэтому разные destination могут получать разные наборы сообщений.
 *
 * Коллекция Sink полностью принадлежит Logger и защищается внутренним mutex.
 *
 * Logger считается валидным, если хотя бы один принадлежащий ему Sink
 * находится в рабочем состоянии.
 *
 * @note Максимальное количество Sink ограничено MAX_SINKS.
 *
 * @note Все операции над коллекцией Sink и запись сообщений
 * синхронизируются одним mutex.
 */
class MultiSinkLogger : public BaseLogger {
private:
	std::vector<sink_ptr> sinks_;
	mutable std::mutex mtx_;

	static constexpr std::size_t MAX_SINKS = 16ul;

private:
	/**
	 * @brief Создает Logger с указанным уровнем и коллекцией Sink.
	 *
	 * Конструктор закрыт, чтобы создание объекта с превышением MAX_SINKS
	 * было невозможно в обход create().
	 *
	 * @param log_level Уровень Logger.
	 * @param sinks Коллекция Sink, владение которой передается Logger.
	 */
	MultiSinkLogger(LogLevel log_level, std::vector<sink_ptr> sinks);

	/**
	 * @brief Проверяет наличие хотя бы одного валидного Sink.
	 *
	 * @return true, если хотя бы один Sink способен выполнять запись.
	 *
	 * @warning Метод не выполняет собственную синхронизацию и должен
	 * вызываться только при уже захваченном mtx_.
	 */
	[[nodiscard]]
	bool checkValidity() const noexcept;

public:
	/**
	 * @brief Создает MultiSinkLogger.
	 *
	 * Владение всеми переданными Sink передается Logger.
	 *
	 * Если количество Sink превышает MAX_SINKS, создание завершается
	 * неуспешно.
	 *
	 * @param log_level Минимальный уровень Logger.
	 * @param sinks Коллекция Sink.
	 *
	 * @return Новый Logger или nullptr, если количество Sink
	 * превышает допустимый предел.
	 */
	[[nodiscard]]
	static std::unique_ptr<MultiSinkLogger> create(
		LogLevel log_level,
		std::vector<sink_ptr> sinks);

	/**
	 * @brief Записывает сообщение во все подходящие Sink.
	 *
	 * Если уровень сообщения не указан, используется default level Logger.
	 *
	 * Сначала применяется общий фильтр Logger. Затем каждый Sink
	 * независимо проверяется на валидность и собственный уровень.
	 *
	 * Один невалидный Sink не препятствует записи в остальные
	 * рабочие Sink.
	 *
	 * @param message Текст сообщения.
	 * @param log_level Уровень сообщения или std::nullopt.
	 */
	void log(std::string_view message, std::optional<LogLevel> log_level) override;

	/**
	 * @brief Проверяет состояние Logger.
	 *
	 * @return true, если хотя бы один Sink находится в рабочем состоянии.
	 */
	[[nodiscard]]
	bool isValid() const override;

	/**
	 * @brief Добавляет новый Sink.
	 *
	 * Владение Sink передается Logger.
	 *
	 * @param new_sink Новый Sink.
	 *
	 * @return true, если Sink успешно добавлен.
	 * Возвращает false при nullptr или достижении MAX_SINKS.
	 */
	bool addSink(sink_ptr new_sink);
};
} // namespace logger
