#pragma once

#include <BaseSink.hpp>
#include <UdpSocket.hpp>

namespace logger::sink {

class SocketSink : public BaseSink {
private:
	net::UdpSocket socket_;

public:
	explicit SocketSink(net::UdpSocket socket);
	SocketSink(net::UdpSocket socket, LogLevel sink_level);

	SocketSink(net::UdpSocket socket,
			   std::unique_ptr<fmt::ILogFormatter> formatter);

	SocketSink(net::UdpSocket socket,
			   LogLevel sink_level,
			   std::unique_ptr<fmt::ILogFormatter> formatter);

	SocketSink(SocketSink&&) noexcept = default;
	SocketSink& operator=(SocketSink&&) noexcept = default;

	void write(const LogMessage& message) override;

	void updateSocket(net::UdpSocket new_socket) noexcept {
		socket_ = std::move(new_socket);
	}

	[[nodiscard]]
	bool isValid() const noexcept override {
		return static_cast<bool>(socket_);
	}

	[[nodiscard]]
	std::pair<std::string, std::uint16_t>
	getDestinationAddr() const {
		return socket_.getDestinationAddr();
	}
};
} // namespace logger::sink
