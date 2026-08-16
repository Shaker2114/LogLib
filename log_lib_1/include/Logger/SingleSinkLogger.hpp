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
 * @brief Универсальный логгер, управляющий одним конкретным приемником логов (Sink).
 *
 * Класс использует вариативные шаблоны (Perfect Forwarding) для динамической сборки
 * синка внутри фабричного метода create<St>(). Это избавляет логгер от жесткой зависимости
 * от конкретных реализаций и позволяет легко расширять систему новыми синками.
 *
 * @note Поддерживаемые типы синков и правила передачи аргументов в create<St>(args...):
 *
 * 1. sink::FileSink   -> Аргументы: (fs::path filepath, [LogLevel sink_level], [std::unique_ptr<ILogFormatter> formatter])
 *                        Принимает от 1 до 3 аргументов. Имеет дефолтный конструктор без параметров.
 *
 * 2. sink::SocketSink -> Аргументы: (std::string ip, std::uint16_t port, [LogLevel sink_level], [std::unique_ptr<ILogFormatter> formatter])
 *                        Принимает от 2 до 4 аргументов. Конструктор по умолчанию ОТСУТСТВУЕТ (требует сокет).
 *                        Внутри фабрики аргументы (ip, port) автоматически извлекаются для сборки net::UdpSocket.
 *
 * @example Примеры использования в клиентском коде:
 * @code
 *   // Создание файлового логгера (уровень синка - Warning):
 *   auto s_file_logger = logger::SingleSinkLogger::create<sink::FileSink>("logs/mylogfile.log", LogLevel::Warning);
 *
 *   // Создание сокетного логгера вещания по UDP (уровень синка - Error):
 *   auto s_sock_logger = logger::SingleSinkLogger::create<sink::SocketSink>("localhost", 8080, LogLevel::Error);
 * @endcode
 */

class SingleSinkLogger : public BaseLogger {
private:
	sink_ptr sink_;
	mutable std::mutex mtx_;

public:
	template <typename St, typename... Args>
	[[nodiscard]] static std::unique_ptr<SingleSinkLogger> create(Args&&... args);

	SingleSinkLogger() noexcept;
	explicit SingleSinkLogger(sink_ptr sink) noexcept;

	void log(std::string_view message, std::optional<LogLevel> log_level) override;

	void setSink(sink_ptr new_sink);

	void setSinkLevel(LogLevel new_sink_level);

	[[nodiscard]]
	std::optional<LogLevel> getSinkLevel() const;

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
