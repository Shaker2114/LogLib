#include <filesystem>
#include <fstream>
#include <memory>

#include <FileSink.hpp>
#include <system_error>

namespace logger::sink {

FileSink::FileSink(fs::path filepath)
	: FileSink(std::move(filepath), LogLevel::Info) {}

FileSink::FileSink(fs::path filepath, LogLevel sink_level)
	: FileSink(std::move(filepath), sink_level, std::make_unique<fmt::DefaultFormatter>()) {}

FileSink::FileSink(fs::path filepath,
		 		   std::unique_ptr<fmt::ILogFormatter> formatter) noexcept
	: FileSink(std::move(filepath), LogLevel::Info, std::move(formatter)) {}

FileSink::FileSink(fs::path filepath,
		 		   LogLevel sink_level,
		 		   std::unique_ptr<fmt::ILogFormatter> formatter) noexcept
	: BaseSink(sink_level, std::move(formatter))
	, filepath_(std::move(filepath))
{
	auto parent_dir = filepath.parent_path();

	std::error_code ec;
	if (!parent_dir.empty() && !fs::exists(parent_dir, ec))
		fs::create_directories(parent_dir, ec);

	if(ec) {
		is_valid_ = false;
		return;
	}

	file_stream_.open(filepath_, std::ios::out | std::ios::app);
	if(!file_stream_.is_open())
		is_valid_ = false;
}

void FileSink::write(const LogMessage& message) {
	if (message.log_level_ < sink_log_level_ || !isValid())
		return;

	++write_counter_;

	if (write_counter_ % CHECK_INTERVAL == 0) {
		std::error_code ec;
		auto current_file_size = fs::file_size(filepath_, ec);
		// TODO: Возможно сделать rotate
		if (!ec && current_file_size >= MAX_FILE_SIZE) {
			is_valid_ = false;
			if (file_stream_.is_open())
				file_stream_.close();

			return;
		}
	}

	file_stream_ << formatter_->makeFormatString(message);

	if (message.log_level_ > LogLevel::Warning)
		file_stream_.flush();
}

void FileSink::setLogFile(fs::path new_path) {
	auto parent_path = new_path.parent_path();

	std::error_code ec;
	if (!parent_path.empty() && !fs::exists(parent_path, ec))
		fs::create_directories(parent_path, ec);

	if (!ec) {
		if (file_stream_.is_open())
			file_stream_.close();

		filepath_ = std::move(new_path);

		file_stream_.open(new_path, std::ios::out | std::ios::app);
		is_valid_ = file_stream_.is_open();
	}
}

} // namespace logger::sink
