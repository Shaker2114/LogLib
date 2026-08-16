#include <filesystem>
#include <fstream>
#include <memory>

#include <FileSink.hpp>
#include <system_error>
#include <utility>

namespace logger::sink {

FileSink::FileSink()
	: BaseSink() {}

FileSink::FileSink(fs::path filepath)
	: FileSink(std::move(filepath), LogLevel::Info) {}

FileSink::FileSink(fs::path filepath, LogLevel sink_level)
	: FileSink(std::move(filepath), sink_level, std::make_unique<fmt::DefaultFormatter>()) {}

FileSink::FileSink(fs::path filepath,
		 		   std::unique_ptr<fmt::ILogFormatter> formatter)
	: FileSink(std::move(filepath), LogLevel::Info, std::move(formatter)) {}

FileSink::FileSink(fs::path filepath,
		 		   LogLevel sink_level,
		 		   std::unique_ptr<fmt::ILogFormatter> formatter)
	: BaseSink(sink_level, std::move(formatter))
	, filepath_(std::move(filepath))
{
	auto parent_dir = filepath_.parent_path();

	std::error_code ec;
	if (!parent_dir.empty() && !fs::exists(parent_dir, ec))
		fs::create_directories(parent_dir, ec);

	if(ec) {
		return;
	}

	file_stream_.open(filepath_, std::ios::out | std::ios::app);
	if(file_stream_.is_open())
		is_valid_ = true;
}

FileSink::FileSink(FileSink&& other) noexcept
	: BaseSink(std::move(other))
	, is_valid_(std::exchange(other.is_valid_, false))
	, filepath_(std::move(other.filepath_))
	, file_stream_(std::move(other.file_stream_))
	, write_counter_(std::exchange(other.write_counter_, 0)) {}

FileSink& FileSink::operator=(FileSink&& other) noexcept {
	if (this != std::addressof(other)) {
		BaseSink::operator=(std::move(other));

		if (file_stream_.is_open())
			file_stream_.close();

		is_valid_ = std::exchange(other.is_valid_, false);
		filepath_ = std::move(other.filepath_);
		file_stream_ = std::move(other.file_stream_);
		write_counter_ = std::exchange(other.write_counter_, 0);
	}

	return *this;
}

void FileSink::write(const LogMessage& message) {
	if (message.log_level_ < sink_log_level_ || !isValid())
		return;

	++write_counter_;

	if (write_counter_ % CHECK_INTERVAL == 0) {
		std::error_code ec;
		auto current_file_size = fs::file_size(filepath_, ec);

		if (!ec && current_file_size >= MAX_FILE_SIZE) {
			is_valid_ = false;
			if (file_stream_.is_open())
				file_stream_.close();

			return;
		}
	}

	file_stream_ << formatter_->makeFormatString(message) << std::flush;

	if (!file_stream_) {
		is_valid_ = false;
		return;
	}
}

bool FileSink::setLogFile(fs::path new_path) {
	auto parent_path = new_path.parent_path();

	std::error_code ec;
	if (!parent_path.empty() && !fs::exists(parent_path, ec))
		fs::create_directories(parent_path, ec);

	if (!ec) {
		std::ofstream tmp_ofs(new_path, std::ios::out | std::ios::app);
		if (!tmp_ofs.is_open())
			return false;

		if (file_stream_.is_open())
			file_stream_.close();

		filepath_ = std::move(new_path);
		file_stream_ = std::move(tmp_ofs);
		write_counter_ = 0;
		is_valid_ = true;

		return true;
	}

	return false;
}

} // namespace logger::sink
