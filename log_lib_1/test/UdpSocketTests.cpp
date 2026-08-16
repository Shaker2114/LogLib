#include <TestFramework.hpp>
#include <TestHelpers.hpp>

#include <UdpSocket.hpp>

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

TEST_CASE(UdpSocket_InvalidAddress) {
	TEST_CHECK(!logger::net::UdpSocket::create("0.0.0.0", 8080).has_value());

	TEST_CHECK(!logger::net::UdpSocket::create("", 8080).has_value());

	TEST_CHECK(!logger::net::UdpSocket::create("this-is-not-an-ip-address", 8080).has_value());
}

TEST_CASE(UdpSocket_Creation) {
	auto socket = logger::net::UdpSocket::create("127.0.0.1", 8080);

	TEST_CHECK(socket.has_value());
	TEST_CHECK(socket->isValid());

	const auto [ip, port] = socket->getDestinationAddr();

	TEST_CHECK(ip == "127.0.0.1");
	TEST_CHECK(port == 8080);
}

TEST_CASE(UdpSocket_Move) {
	auto socket = logger::net::UdpSocket::create("127.0.0.1", 8080);

	TEST_CHECK(socket.has_value());

	logger::net::UdpSocket moved = std::move(socket.value());

	TEST_CHECK(moved.isValid());
	TEST_CHECK(!socket->isValid());
}

TEST_CASE(UdpSocket_Send) {
	test::UdpReceiver receiver;

	auto socket = logger::net::UdpSocket::create("127.0.0.1", receiver.port());

	TEST_CHECK(socket.has_value());

	socket->sendData("UDP test message");

	TEST_CHECK(receiver.receive() == "UDP test message");
}
