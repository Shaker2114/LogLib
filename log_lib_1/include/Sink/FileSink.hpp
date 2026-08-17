#pragma once

#include <filesystem>
#include <fstream>

#include <BaseSink.hpp>

namespace logger::sink {

namespace fs = std::filesystem;

/**
 * @class FileSink
 * @brief Sink для записи лог-сообщений в текстовый файл.
 *
 * FileSink владеет std::ofstream и автоматически управляет временем
 * жизни файлового потока по принципу RAII.
 *
 * При создании Sink автоматически создаются отсутствующие родительские
 * директории указанного файла.
 *
 * Сообщения записываются в режиме append, поэтому существующее содержимое
 * лог-файла не удаляется.
 *
 * После каждой успешной записи поток сбрасывается с помощью flush(),
 * чтобы сообщение сразу становилось доступно в файле.
 *
 * FileSink периодически проверяет размер лог-файла. При достижении
 * установленного ограничения дальнейшая запись прекращается.
 *
 * @note Ограничение размера является периодической защитной проверкой,
 * а не строгим гарантированным пределом размера файла.
 *
 * @note Предполагается монопольное владение конкретным лог-файлом:
 * один файл должен обслуживаться одним экземпляром FileSink.
 *
 * @note Потокобезопасность при использовании через Logger обеспечивается
 * mutex-ом Logger.
 */
class FileSink : public BaseSink {
private:
	bool is_valid_{false};
	fs::path filepath_;
	std::ofstream file_stream_;
	std::uint32_t write_counter_{0};

	static constexpr std::uint32_t CHECK_INTERVAL = 100;
	static constexpr std::uintmax_t MAX_FILE_SIZE = 2ul * 1024ul * 1024ul * 1024ul;

public:
	/**
	 * @brief Создает пустой невалидный FileSink с уровнем Info и DefaultFormatter.
	 */
	FileSink();

	/**
	 * @brief Создает FileSink с уровнем Info и DefaultFormatter.
	 *
	 * @param filepath Путь к лог-файлу.
	 */
	explicit FileSink(fs::path filepath);

	/**
	 * @brief Создает FileSink с указанным уровнем логирования.
	 */
	FileSink(fs::path filepath, LogLevel sink_level);

	/**
	 * @brief Создает FileSink с пользовательским formatter.
	 */
	FileSink(fs::path filepath,
			 std::unique_ptr<fmt::ILogFormatter> formatter);

	/**
	 * @brief Создает FileSink с указанным уровнем и formatter.
	 *
	 * При необходимости создаются отсутствующие родительские директории.
	 * Если файл открыть не удалось, объект создается в невалидном состоянии.
	 */
	FileSink(fs::path filepath,
			 LogLevel sink_level,
			 std::unique_ptr<fmt::ILogFormatter> formatter);

	FileSink(FileSink&& other) noexcept;
	FileSink& operator=(FileSink&& other) noexcept;

	/**
	 * @brief Записывает сообщение в лог-файл.
	 *
	 * Сообщение игнорируется, если его уровень ниже уровня Sink
	 * или если FileSink находится в невалидном состоянии.
	 *
	 * После записи поток принудительно сбрасывается.
	 * При ошибке записи FileSink переводится в невалидное состояние.
	 *
	 * @param message Лог-сообщение.
	 */
	void write(const LogMessage& message) override;

	/**
	 * @brief Изменяет файл, используемый для дальнейшего логирования.
	 *
	 * Новый файл сначала открывается во временном std::ofstream.
	 * Текущий файл заменяется только после успешного открытия нового,
	 * поэтому при ошибке исходный destination остается неизменным.
	 *
	 * При успешной смене файла счетчик периодической проверки размера
	 * сбрасывается.
	 *
	 * @param new_path Путь к новому лог-файлу.
	 * @return true, если новый файл успешно открыт и установлен,
	 * иначе false.
	 */
	bool setLogFile(fs::path new_path);

	/**
	 * @brief Возвращает текущий путь лог-файла.
	 */
	[[nodiscard]]
	const fs::path& getLogFile() const noexcept {
		return filepath_;
	}

	/**
	 * @brief Проверяет текущее состояние файлового Sink.
	 *
	 * @return true, если файл успешно открыт и Sink способен выполнять запись.
	 */
	[[nodiscard]]
	bool isValid() const noexcept override {
		return is_valid_ && file_stream_.is_open();
	}
};
} // namespace logger::sink
