#pragma once

#include <filesystem>
#include <fstream>

#include <BaseSink.hpp>

namespace logger::sink {

namespace fs = std::filesystem;

/*
Обоснование архитектурного решения:
Файловый поток удерживается открытым в течение всего времени жизни объекта (от конструктора до деструктора).
Это сделано намеренно из соображений производительности, чтобы исключить дорогостоящие
системные операции открытия/закрытия файла на каждую запись в методе write().

Данный подход накладывает ограничение монопольного владения: предполагается, что для каждого конкретного
файла на диске создается строго один экземпляр FileSink (Singleton), либо разные логгеры пишут в изолированные
файлы (например, network.log, db.log).
*/

// TODO: mutex/lock_guard для синхронизации написания из нескольких потоков

class FileSink : public BaseSink {
private:
	bool is_valid_{false};
	fs::path filepath_;
	std::ofstream file_stream_;
	std::uint32_t write_counter_{0};

	static constexpr std::uint32_t CHECK_INTERVAL = 100;
	static constexpr std::uintmax_t MAX_FILE_SIZE = 100ul * 1024ul * 1024ul;

public:
	FileSink();
	explicit FileSink(fs::path filepath);
	FileSink(fs::path filepath, LogLevel sink_level);

	FileSink(fs::path filepath,
			 std::unique_ptr<fmt::ILogFormatter> formatter) noexcept;

	FileSink(fs::path filepath,
			 LogLevel sink_level,
			 std::unique_ptr<fmt::ILogFormatter> formatter) noexcept;

	FileSink(FileSink&& other) noexcept;
	FileSink& operator=(FileSink&& other) noexcept;

	void write(const LogMessage& message) override;

	void setLogFile(fs::path new_path);

	[[nodiscard]]
	const fs::path& getLogFile() const noexcept {
		return filepath_;
	}

	[[nodiscard]]
	bool isValid() const noexcept override {
		return is_valid_ && file_stream_.is_open();
	}
};
} // namespace logger::sink
