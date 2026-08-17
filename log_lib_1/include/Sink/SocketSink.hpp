#pragma once

#include <BaseSink.hpp>
#include <UdpSocket.hpp>

namespace logger::sink {

/**
 * @class SocketSink
 * @brief Sink для отправки лог-сообщений через UDP.
 *
 * SocketSink владеет экземпляром UdpSocket и передает через него
 * отформатированные лог-сообщения на заранее заданный IPv4 endpoint.
 *
 * Интерфейс записи не отличается от других Sink-ов, поэтому SocketSink
 * может использоваться Logger-ом так же, как FileSink.
 *
 * @note Доставка UDP является best-effort: отсутствие получателя,
 * потеря пакета или ошибка сети не приводят к исключению из write().
 *
 * @note SocketSink является sender-only компонентом. Прием сообщений
 * выполняется отдельным приложением или другим UDP receiver.
 *
 * @note Потокобезопасность при использовании через Logger обеспечивается
 * самим Logger.
 */
class SocketSink : public BaseSink {
private:
	net::UdpSocket socket_;

public:
	/**
	 * @brief Создает SocketSink с уровнем Info и DefaultFormatter.
	 *
	 * @param socket Инициализированный UDP-сокет.
	 */
	explicit SocketSink(net::UdpSocket socket);

	/**
	 * @brief Создает SocketSink с указанным UDP-сокетом и минимальным уровнем.
	 */
	SocketSink(net::UdpSocket socket, LogLevel sink_level);

	/**
	 * @brief Создает SocketSink с указанным UDP-сокетом и пользовательским formatter.
	 */
	SocketSink(net::UdpSocket socket,
			   std::unique_ptr<fmt::ILogFormatter> formatter);

	/**
	 * @brief Создает SocketSink с указанным UDP-сокетом, уровнем и formatter.
	 */
	SocketSink(net::UdpSocket socket,
			   LogLevel sink_level,
			   std::unique_ptr<fmt::ILogFormatter> formatter);

	SocketSink(SocketSink&&) noexcept = default;
	SocketSink& operator=(SocketSink&&) noexcept = default;

	/**
	 * @brief Отправляет лог-сообщение через UDP.
	 *
	 * Сообщение игнорируется, если его уровень ниже минимального
	 * уровня данного Sink.
	 *
	 * Отформатированная строка передается в UdpSocket::sendData().
	 *
	 * @param message Лог-сообщение.
	 */
	void write(const LogMessage& message) override;

	/**
	 * @brief Заменяет UDP-сокет, используемый данным Sink.
	 *
	 * Владение новым socket полностью передается SocketSink.
	 * Предыдущий socket освобождается средствами RAII.
	 *
	 * @param new_socket Новый UDP-сокет.
	 */
	void updateSocket(net::UdpSocket new_socket) noexcept {
		socket_ = std::move(new_socket);
	}

	/**
	 * @brief Проверяет состояние UDP destination.
	 *
	 * @return true, если внутренний UdpSocket валиден.
	 */
	[[nodiscard]]
	bool isValid() const noexcept override {
		return static_cast<bool>(socket_);
	}

	/**
	 * @brief Возвращает текущий UDP endpoint назначения.
	 *
	 * @return Пара {IPv4-адрес, порт}.
	 */
	[[nodiscard]]
	std::pair<std::string, std::uint16_t>
	getDestinationAddr() const {
		return socket_.getDestinationAddr();
	}
};
} // namespace logger::sink
