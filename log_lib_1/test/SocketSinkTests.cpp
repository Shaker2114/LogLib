#include <TestFramework.hpp>
#include <TestHelpers.hpp>

#include <SocketSink.hpp>
#include <UdpSocket.hpp>

#include <memory>

using logger::details::LogLevel;

TEST_CASE(SocketSink_Send) {
	test::UdpReceiver receiver;

	auto socket = logger::net::UdpSocket::create("127.0.0.1", receiver.port());

	TEST_CHECK(socket.has_value());

	logger::sink::SocketSink sink(std::move(socket.value()), LogLevel::Info, std::make_unique<test::RawFormatter>());

	TEST_CHECK(sink.isValid());

	sink.write(test::makeMessage("socket sink", LogLevel::Info));

	TEST_CHECK(receiver.receive() == "socket sink\n");
}

TEST_CASE(SocketSink_Filtering) {
	test::UdpReceiver receiver;

	auto socket = logger::net::UdpSocket::create("127.0.0.1", receiver.port());

	TEST_CHECK(socket.has_value());

	logger::sink::SocketSink sink(std::move(socket.value()), LogLevel::Error, std::make_unique<test::RawFormatter>());

	sink.write(test::makeMessage("should not arrive", LogLevel::Info));

	TEST_CHECK(receiver.receive().empty());
}

TEST_CASE(SocketSink_ReportsDestination)
{
	test::UdpReceiver receiver;

	auto socket = logger::net::UdpSocket::create("127.0.0.1", receiver.port());

	TEST_CHECK(socket.has_value());

	logger::sink::SocketSink sink(
		std::move(socket.value()),
		LogLevel::Info,
		std::make_unique<test::RawFormatter>()
	);

	const auto [ip, port] = sink.getDestinationAddr();

	TEST_CHECK(ip == "127.0.0.1");
	TEST_CHECK(port == receiver.port());
}
