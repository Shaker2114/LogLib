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

namespace logger::net {

/*
TODO: Обосновать выбор UdpSocket
*/

class UdpSocket {
private:
	std::int32_t fd_{-1};
	sockaddr_in dest_addr_{};

	UdpSocket() = default;

	bool initAddress(const std::string& ip, std::uint16_t port) noexcept;

public:
	[[nodiscard]]
	static std::optional<UdpSocket> create(const std::string& ip, std::uint16_t port) noexcept;

	~UdpSocket() {
		closeFd();
	}

	UdpSocket(const UdpSocket&) = delete;
	UdpSocket& operator=(const UdpSocket&) = delete;
	// Move-only
	UdpSocket(UdpSocket&& other) noexcept;
	UdpSocket& operator=(UdpSocket&& other) noexcept;

	explicit operator bool() const noexcept;

	[[nodiscard]]
	std::int32_t getFd() const noexcept {
		return fd_;
	}

	[[nodiscard]]
	std::optional<std::pair<std::string, std::uint16_t>> getDestinationAddr() const noexcept;

	[[nodiscard]]
	bool isValid() const noexcept {
		return fd_ != -1;
	}

	void closeFd() noexcept;
	void sendData(std::string_view msg) noexcept;
};
} // namespace logger::net
