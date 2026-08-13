#pragma once

#include <filesystem>
#include <fstream>

#include <BaseSink.hpp>

namespace logger::sink {

class FileSink : public BaseSink {
private:
	std::ofstream _file_stream;

public:
	FileSink(std::filesystem::path filename);
	void write(const LogMessage& message) override;
};
} // namespace logger::sink
