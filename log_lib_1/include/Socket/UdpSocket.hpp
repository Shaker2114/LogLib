#pragma once

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <utility>
#include <string>
#include <string_view>
#include <cstdint>
#include <optional>

#include <NonCopyable.hpp>

namespace logger::net {

/**
 * @class UdpSocket
 * @brief RAII-обертка над UDP-сокетом, предназначенная для отправки данных.
 *
 * Класс является sender-only транспортом: он хранит адрес назначения
 * и отправляет UDP-сообщения с помощью sendto().
 *
 * Явный bind() для отправителя не выполняется. При отправке операционная
 * система автоматически выбирает локальный адрес и порт.
 *
 * UdpSocket владеет файловым дескриптором сокета и автоматически закрывает
 * его при уничтожении объекта.
 *
 * @note Класс является move-only.
 *
 * @note Отправка использует best effort семантику UDP. Метод sendData()
 * не подтверждает доставку датаграммы и намеренно не передает ошибку
 * отправки вызывающему коду.
 *
 * @note Адрес 0.0.0.0 не является допустимым адресом назначения.
 */
class UdpSocket : private utils::NonCopyable {
private:
	std::int32_t fd_{-1};
	sockaddr_in dest_addr_{};

	UdpSocket() = default;

	/**
	 * @brief Инициализирует адрес назначения.
	 *
	 * Поддерживаются IPv4-адреса и специальное имя "localhost",
	 * преобразуемое в 127.0.0.1.
	 *
	 * @param ip IPv4-адрес назначения или "localhost".
	 * @param port Порт назначения.
	 * @return true при успешной инициализации адреса, иначе false.
	 */
	bool initAddress(const std::string& ip, std::uint16_t port) noexcept;

public:
	/**
	 * @brief Создает UDP-сокет для отправки данных на указанный адрес.
	 *
	 * @param ip IPv4-адрес назначения или "localhost".
	 * @param port Порт назначения.
	 *
	 * @return Инициализированный UdpSocket при успехе или std::nullopt
	 * при некорректном адресе либо ошибке создания системного сокета.
	 */
	[[nodiscard]]
	static std::optional<UdpSocket> create(const std::string& ip, std::uint16_t port) noexcept;

	/**
	 * @brief Закрывает принадлежащий объекту файловый дескриптор.
	 */
	~UdpSocket() {
		closeFd();
	}

	UdpSocket(UdpSocket&& other) noexcept;
	UdpSocket& operator=(UdpSocket&& other) noexcept;

	/**
	 * @brief Проверяет наличие валидного сокета.
	 *
	 * @return true, если объект владеет открытым файловым дескриптором.
	 */
	explicit operator bool() const noexcept;

	/**
	 * @brief Возвращает файловый дескриптор сокета.
	 *
	 * @return Файловый дескриптор или -1 для невалидного объекта.
	 */
	[[nodiscard]]
	std::int32_t getFd() const noexcept {
		return fd_;
	}

	/**
	 * @brief Возвращает текущий адрес назначения.
	 *
	 * @return Пара {IPv4-адрес, порт}. Для невалидного сокета
	 * возвращается {"", 0}.
	 */
	[[nodiscard]]
	std::pair<std::string, std::uint16_t> getDestinationAddr() const;

	/**
	 * @brief Проверяет состояние UDP-сокета.
	 *
	 * @return true, если объект владеет валидным файловым дескриптором.
	 */
	[[nodiscard]]
	bool isValid() const noexcept {
		return fd_ != -1;
	}

	/**
	 * @brief Закрывает файловый дескриптор сокета.
	 *
	 * Повторный вызов безопасен. После закрытия объект становится невалидным.
	 */
	void closeFd() noexcept;

	/**
	 * @brief Отправляет данные на сохраненный адрес назначения.
	 *
	 * Если сокет невалиден или сообщение пустое, операция игнорируется.
	 *
	 * @param msg Данные для отправки.
	 */
	void sendData(std::string_view msg) noexcept;
};
} // namespace logger::net
