#pragma once

#include <cstddef>

#include <BaseSink.hpp>
#include <UdpSocket.hpp>

namespace logger::sink {

class SocketSink : public BaseSink {
private:
	net::UdpSocket socket_;

public:
	SocketSink(std::string ip, std::uint16_t port);
	void write(const LogMessage& message) override {
		if (message.log_level_ < sink_log_level_) {
			return;
		}

		
	}
};
} // namespace logger::sink
