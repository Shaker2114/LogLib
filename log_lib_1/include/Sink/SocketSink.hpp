#pragma once

#include <cstddef>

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

	void write(const LogMessage& message) override;
};
} // namespace logger::sink
