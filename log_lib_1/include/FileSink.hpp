#pragma once

#include <filesystem>

#include <BaseSink.hpp>

namespace Logger::sink {

class FileSink : public ILogSink {
public:
	FileSink(std::filesystem::path filename);
	void write(const LogMessage& message) override;

private:
	std::filesystem::path _file_buffer;
};
} // namespace Logger::sink
