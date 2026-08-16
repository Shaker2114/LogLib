#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#include <unistd.h>
#include <fstream>
#include <chrono>
#include <array>

#include <TestHelpers.hpp>

namespace test {

namespace fs = std::filesystem;

UdpReceiver::UdpReceiver() {
	fd_ = socket(AF_INET, SOCK_DGRAM, 0);

	if (fd_ == -1) {
		throw std::runtime_error("socket() failed");
	}

	sockaddr_in addr{};
	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	addr.sin_port = htons(0);

	if (bind(fd_, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == -1) {
		close(fd_);
		throw std::runtime_error("bind() failed");
	}

	socklen_t addr_len = sizeof(addr);

	if (getsockname(fd_, reinterpret_cast<sockaddr*>(&addr), &addr_len) == -1) {
		close(fd_);
		throw std::runtime_error("getsockname() failed");
	}

	port_ = ntohs(addr.sin_port);

	timeval timeout{};
	timeout.tv_sec = 1;
	timeout.tv_usec = 0;

	setsockopt(fd_, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
}

UdpReceiver::~UdpReceiver() {
	if (fd_ != -1) {
		close(fd_);
	}
}

std::uint16_t UdpReceiver::port() const noexcept {
	return port_;
}

std::string UdpReceiver::receive() {
	std::array<char, 4096> buffer{};

	const ssize_t received = recvfrom(fd_, buffer.data(), buffer.size(), 0, nullptr, nullptr);

	if (received <= 0) {
		return {};
	}

	return {buffer.data(), static_cast<std::size_t>(received)};
}

//--------------------------------------------------------------------------

std::string RawFormatter::makeFormatString(const logger::details::LogMessage& msg) const {
	return msg.message_ + '\n';
}

//--------------------------------------------------------------------------

fs::path makeTestDirectory() {
	const fs::path dir = fs::temp_directory_path() / ("loglib_tests_" + std::to_string(getpid()));

	std::error_code ec;
	fs::remove_all(dir, ec);

	if (!fs::create_directories(dir, ec) && ec) {
		throw std::runtime_error("cannot create test directory");
	}

	return dir;
}

//--------------------------------------------------------------------------

std::string readFile(const fs::path& path) {
	std::ifstream file(path);

	std::ostringstream oss;
	oss << file.rdbuf();

	return oss.str();
}

//--------------------------------------------------------------------------

logger::details::LogMessage makeMessage(std::string text, logger::details::LogLevel level)
{
	return logger::details::LogMessage{
		std::move(text),
		level,
		std::chrono::system_clock::now()
	};
}

} // namespace test
