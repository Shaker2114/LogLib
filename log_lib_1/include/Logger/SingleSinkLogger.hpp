#pragma once

#include <memory>
#include <utility>

#include <BaseLogger.hpp>

namespace logger {

// TODO: Создать сокет net::UdpSocket::create(ip, port);

class SingleSinkLogger : public details::BaseLogger {
private:
	sink_ptr sink_;

public:
	using LogLevel = logger::details::LogLevel;

	explicit SingleSinkLogger(std::string filename,
							  std::optional<LogLevel> default_level = std::nullopt)
		: BaseLogger(default_level)
		, sink_(std::make_unique<sink::FileSink>(std::move(filename))) {}

	// TODO написать реализацию конструктора для SocketSink
	SingleSinkLogger(std::string ip,
					 std::uint16_t port,
					 std::optional<LogLevel> default_level = std::nullopt)
		: BaseLogger(default_level)
		, sink_(std::make_unique<sink::SocketSink>(std::move(ip), port)) {}

	void log(std::string_view message,
			 std::optional<LogLevel> log_level = std::nullopt) override;
};

/*
1) auto sf_logger1 = logger::LoggerFactory::create<SingleSinkLogger>("mylogs.txt"s, LogLevel::Warning);
sf_logger1.log("Hello"s);
sf_logger1.log(std::string("Hello"));
sf_logger1.log("Hello");
sf_logger1.log("Hello"sv);
std::string str = "hello";
sf_logger1.log(str);

2) auto ss_logger2 = logger::LoggerFactory::create<SingleSinkLogger>("localhost", 8080, LogLevel::Error);
3) auto sf_logger1 = logger::LoggerFactory::create<SingleSinkLogger>("mylogs.txt");
4) auto ss_logger2 = logger::LoggerFactory::create<SingleSinkLogger>("localhost", 8080);
*/

} // namespace logger
