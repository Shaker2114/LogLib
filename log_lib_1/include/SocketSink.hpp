#pragma once

#include <cstddef>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <BaseSink.hpp>

namespace Logger::sink {

class SocketSink : public ILogSink {
public:
	SocketSink(std::string_view ip, std::uint16_t port);
	void write(const LogMessage& message) override {
		// std::byte a;
	}

private:
	sockaddr_in _addr;
};
} // namespace Logger::sink
