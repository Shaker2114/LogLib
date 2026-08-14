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
			   std::unique_ptr<fmt::ILogFormatter> formatter) noexcept;

	SocketSink(net::UdpSocket socket,
			   LogLevel sink_level,
			   std::unique_ptr<fmt::ILogFormatter> formatter) noexcept;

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
	decltype(auto) getDestinationAddr() const noexcept {
		return socket_.getDestinationAddr();
	}
};
} // namespace logger::sink
