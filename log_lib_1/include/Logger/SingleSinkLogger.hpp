#pragma once

#include <memory>
#include <tuple>
#include <type_traits>
#include <utility>
#include <mutex>

#include <SocketSink.hpp>
#include <BaseLogger.hpp>

namespace logger {

namespace fs = std::filesystem;

/**
 * @class SingleSinkLogger
 * @brief Logger, владеющий одним Sink.
 *
 * Используется для логирования в один destination, например только
 * в файл или только через UDP.
 *
 * Sink хранится в std::unique_ptr и полностью принадлежит Logger.
 * Доступ к Sink и его lifetime защищаются внутренним mutex.
 *
 * При создании Logger из Sink его начальный default level устанавливается
 * равным уровню Sink. После создания уровни Logger и Sink могут изменяться
 * независимо друг от друга.
 *
 * @note Все операции, использующие или заменяющие Sink, синхронизируются
 * одним mutex.
 */
class SingleSinkLogger : public BaseLogger {
private:
	sink_ptr sink_;
	mutable std::mutex mtx_;

public:
	/**
	 * @brief Создает SingleSinkLogger с Sink указанного типа.
	 *
	 * Для обычных Sink аргументы напрямую передаются их конструктору.
	 * Для SocketSink сначала создается UdpSocket. Если создание UDP-сокета
	 * завершилось ошибкой, возвращается nullptr.
	 *
	 * @tparam St Тип Sink. Должен наследоваться от BaseSink.
	 * @tparam Args Типы аргументов конструктора Sink.
	 *
	 * @param args Аргументы создания Sink.
	 *
	 * @return Новый Logger при успешном создании Sink,
	 * иначе nullptr.
	 */
	template <typename St, typename... Args>
	[[nodiscard]] static std::unique_ptr<SingleSinkLogger> create(Args&&... args);

	/**
	 * @brief Создает Logger без Sink.
	 *
	 * Такой Logger находится в невалидном состоянии до установки Sink.
	 */
	SingleSinkLogger() noexcept;

	/**
	 * @brief Создает Logger и передает ему владение Sink.
	 *
	 * Начальный default level Logger устанавливается равным уровню Sink.
	 * Если передан nullptr, Logger создается без рабочего destination.
	 *
	 * @param sink Sink, владение которым передается Logger.
	 */
	explicit SingleSinkLogger(sink_ptr sink) noexcept;

	/**
	 * @brief Записывает сообщение через принадлежащий Logger Sink.
	 *
	 * Если уровень сообщения не указан, используется default level Logger.
	 *
	 * Сообщение игнорируется, если:
	 * - Sink отсутствует;
	 * - уровень сообщения ниже default level Logger;
	 * - Sink находится в невалидном состоянии;
	 * - Sink самостоятельно отфильтровал сообщение по своему уровню.
	 *
	 * Вся операция выполняется под mutex, что защищает Sink
	 * от одновременной замены через setSink().
	 *
	 * @param message Текст сообщения.
	 * @param log_level Уровень сообщения или std::nullopt.
	 */
	void log(std::string_view message, std::optional<LogLevel> log_level) override;

	/**
	 * @brief Заменяет текущий Sink.
	 *
	 * Владение new_sink полностью передается Logger.
	 * Допускается передача nullptr, после чего Logger становится невалидным.
	 *
	 * @param new_sink Новый Sink.
	 */
	void setSink(sink_ptr new_sink);

	/**
	 * @brief Изменяет минимальный уровень принадлежащего Sink.
	 *
	 * Если Sink отсутствует, операция ничего не делает.
	 *
	 * @param new_sink_level Новый уровень Sink.
	 */
	void setSinkLevel(LogLevel new_sink_level);

	/**
	 * @brief Возвращает уровень принадлежащего Sink.
	 *
	 * @return Уровень Sink или std::nullopt, если Sink отсутствует.
	 */
	[[nodiscard]]
	std::optional<LogLevel> getSinkLevel() const;

	/**
	 * @brief Проверяет состояние Logger.
	 *
	 * @return true, если Logger владеет валидным Sink.
	 */
	[[nodiscard]]
	bool isValid() const override;
};

template <typename St, typename... Args>
std::unique_ptr<SingleSinkLogger> SingleSinkLogger::create(Args&&... args) {
	static_assert(std::is_base_of_v<sink::BaseSink, St>, "St must derive from BaseSink");

	if constexpr (std::is_same_v<St, sink::SocketSink>) {
		static_assert(sizeof...(args) >= 2 && sizeof...(args) <= 4,
					  "SocketSink requires at least (IP, Port) and 4 arguments maximum");

		auto tuple_args = std::forward_as_tuple(std::forward<Args>(args)...);

		decltype(auto) ip = std::get<0>(tuple_args);
		decltype(auto) port = std::get<1>(tuple_args);

		auto socket = net::UdpSocket::create(
			std::forward<decltype(ip)>(ip),
			std::forward<decltype(port)>(port)
		);

		if (!socket.has_value()) {
			return nullptr;
		}

		constexpr std::size_t num_args = sizeof...(args);

		if constexpr (num_args == 2) {
			auto exact_sink = std::make_unique<sink::SocketSink>(std::move(socket.value()));
			return std::make_unique<SingleSinkLogger>(std::move(exact_sink));
		}
		else if constexpr (num_args == 3) {
			decltype(auto) arg3 = std::get<2>(tuple_args);
			auto exact_sink = std::make_unique<sink::SocketSink>(
				std::move(socket.value()),
				std::forward<decltype(arg3)>(arg3)
			);
			return std::make_unique<SingleSinkLogger>(std::move(exact_sink));
		}
		else if constexpr (num_args == 4) {
			decltype(auto) arg3 = std::get<2>(tuple_args);
			decltype(auto) arg4 = std::get<3>(tuple_args);
			auto exact_sink = std::make_unique<sink::SocketSink>(
				std::move(socket.value()),
				std::forward<decltype(arg3)>(arg3),
				std::forward<decltype(arg4)>(arg4)
			);
			return std::make_unique<SingleSinkLogger>(std::move(exact_sink));
		}
	}
	else {
		// FileSink
		auto exact_sink = std::make_unique<St>(std::forward<Args>(args)...);
		return std::make_unique<SingleSinkLogger>(std::move(exact_sink));
	}
}

} // namespace logger
