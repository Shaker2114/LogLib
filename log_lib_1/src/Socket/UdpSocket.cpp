#include <arpa/inet.h>
#include <memory>
#include <array>

#include <UdpSocket.hpp>

namespace logger::net {

UdpSocket::UdpSocket(UdpSocket&& other) noexcept
	: fd_(std::exchange(other.fd_, -1))
	, dest_addr_(other.dest_addr_) {}

UdpSocket& UdpSocket::operator=(UdpSocket&& other) noexcept {
	if (this != &other) {
		closeFd();
		fd_ = std::exchange(other.fd_, -1);
		dest_addr_ = other.dest_addr_;
		other.dest_addr_ = {};
	}

	return *this;
}

void UdpSocket::closeFd() noexcept {
	if (isValid()) {
		close(fd_);
		fd_ = -1;
	}
}

bool UdpSocket::initAddress(const std::string& ip, std::uint16_t port) noexcept {
	dest_addr_ = {};
	dest_addr_.sin_family = AF_INET;
	dest_addr_.sin_port = htons(port);

	if (ip.empty() || ip == "0.0.0.0") {
		dest_addr_.sin_addr.s_addr = INADDR_ANY;
		return true;
	}

	if (ip == "localhost") {
		return inet_pton(AF_INET, "127.0.0.1", std::addressof(dest_addr_.sin_addr)) > 0;
	}

	return inet_pton(AF_INET, ip.c_str(), std::addressof(dest_addr_.sin_addr)) > 0;
}

[[nodiscard]]
std::optional<UdpSocket> UdpSocket::create(const std::string& ip, std::uint16_t port) noexcept {
	UdpSocket sock;

	if (!sock.initAddress(ip, port)) {  // dest_addr_ is always valid
 		return std::nullopt;
	}

	sock.fd_ = socket(AF_INET, SOCK_DGRAM, 0);
	if (!sock.isValid()) {
		return std::nullopt;
	}

	return sock;
}

bool UdpSocket::sendData(std::string_view msg) noexcept {
	if (!isValid()) {
		return false;
	}
	if (msg.empty()) {
		return true;
	}

	auto result = sendto(fd_, msg.data(), msg.size(), 0,
						 reinterpret_cast<const sockaddr*>(std::addressof(dest_addr_)), sizeof(dest_addr_));
	return result != -1;
}

UdpSocket::operator bool() const noexcept {
	return isValid();
}

[[nodiscard]]
std::optional<std::pair<std::string, std::uint16_t>> UdpSocket::getDestinationAddr() const noexcept {
	if (!isValid()) {
		return std::nullopt;
	}

	std::array<char, INET_ADDRSTRLEN> ip_str{};
	if (inet_ntop(AF_INET, std::addressof(dest_addr_.sin_addr), ip_str.data(), ip_str.size()) == nullptr) {
		return std::nullopt;
	}

	std::uint16_t port = ntohs(dest_addr_.sin_port);

	return std::pair(std::string(ip_str.data()), port);
}
} // namespace logger::net
