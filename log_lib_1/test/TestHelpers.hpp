#pragma once

#include <filesystem>
#include <string>

#include <LogFormatter.hpp>
#include <Details.hpp>

namespace test {

namespace fs = std::filesystem;

class UdpReceiver {
private:
	int fd_{-1};
	std::uint16_t port_{0};

public:
	UdpReceiver();

	~UdpReceiver();

	UdpReceiver(const UdpReceiver&) = delete;
	UdpReceiver& operator=(const UdpReceiver&) = delete;

	std::uint16_t port() const noexcept;

	std::string receive();
};

class RawFormatter : public logger::fmt::ILogFormatter {
public:
    std::string makeFormatString(const logger::details::LogMessage& msg) const override;
};

logger::details::LogMessage makeMessage(
    std::string text,
    logger::details::LogLevel level = logger::details::LogLevel::Info
);

fs::path makeTestDirectory();

std::string readFile(const fs::path& path);

} // namespace test
