#include <SocketSink.hpp>

namespace logger::sink {

SocketSink::SocketSink(net::UdpSocket socket)
		: BaseSink()
		, socket_(std::move(socket)) {}

SocketSink::SocketSink(net::UdpSocket socket, LogLevel sink_level)
	: BaseSink(sink_level)
	, socket_(std::move(socket)) {}

SocketSink::SocketSink(net::UdpSocket socket,
		   			   std::unique_ptr<fmt::ILogFormatter> formatter) noexcept
	: BaseSink(std::move(formatter))
	, socket_(std::move(socket)) {}

SocketSink::SocketSink(net::UdpSocket socket,
					   LogLevel sink_level,
					   std::unique_ptr<fmt::ILogFormatter> formatter) noexcept
	: BaseSink(sink_level, std::move(formatter))
	, socket_(std::move(socket)) {}

void SocketSink::write(const LogMessage& message) {
	if (message.log_level_ < sink_log_level_)
		return;

	socket_.sendData(formatter_->makeFormatString(message));
}
} // namespace logger::sink

