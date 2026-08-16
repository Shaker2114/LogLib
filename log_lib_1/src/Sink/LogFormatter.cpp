#include <iomanip>
#include <sstream>
#include <array>

#include <LogFormatter.hpp>

namespace logger::fmt {

[[nodiscard]]
std::string_view DefaultFormatter::levelToString(LogLevel log_level) const noexcept {
	switch(log_level) {
	case LogLevel::Info:
		return "Info";
	case LogLevel::Warning:
		return "Warning";
	case LogLevel::Error:
		return "Error";
	}

	return "Unknown";
}

[[nodiscard]]
std::string DefaultFormatter::makeFormatString(const LogMessage& msg) const {
	// [2026-08-13 18:10:23.456] [ERROR] MyMessage23454
	std::time_t log_time = std::chrono::system_clock::to_time_t(msg.time_);
	std::tm tm_local{};

	if (::localtime_r(std::addressof(log_time), std::addressof(tm_local)) == nullptr)
		return {};

	constexpr std::size_t TIME_BUFFER_SIZE = 20ul;
	std::array<char, TIME_BUFFER_SIZE> format_buffer;

	if (std::strftime(
			format_buffer.data(),
			format_buffer.size(),
			"%Y-%m-%d %H:%M:%S",
			std::addressof(tm_local)) == 0)
	{
		return {};
	}

	auto duration = msg.time_.time_since_epoch();
	auto mills = std::chrono::duration_cast<std::chrono::milliseconds>(duration).count() % 1000;

	std::ostringstream oss;
	oss << "[" << format_buffer.data() << "." << std::setfill('0') << std::setw(3) << mills << "] "
		<< "[" << std::left << std::setfill(' ') << std::setw(7) << levelToString(msg.log_level_) << "] "
		<< std::right << msg.message_ << '\n';

	return oss.str();
}
} // namespace logger::fmt
