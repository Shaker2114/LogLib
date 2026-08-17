# LogLib

LogLib — потокобезопасная библиотека логирования на C++17.

Библиотека предоставляет логгеры для записи сообщений в один или несколько
независимых получателей (`Sink`). В текущей реализации поддерживается запись
логов в файл и отправка сообщений через UDP.

## Возможности

- уровни логирования `Info`, `Warning` и `Error`;
- отдельная фильтрация сообщений на уровне Logger и Sink;
- запись логов в файл через `FileSink`;
- отправка логов через UDP с помощью `SocketSink`;
- одновременная запись в несколько Sink через `MultiSinkLogger`;
- пользовательские форматтеры сообщений;
- потокобезопасное использование Logger;
- возможность изменения уровня логирования во время работы;
- RAII-управление файлами и UDP-сокетами;
- поддержка static и shared сборки;
- набор тестов для основных компонентов библиотеки.

Библиотека требует C++17 и предназначена для Linux.

---

## Архитектура

Библиотека построена вокруг трех основных компонентов: `Logger`, `Sink`
и `ILogFormatter`.

`Logger` предоставляет пользовательский интерфейс для логирования и отвечает
за фильтрацию сообщений и синхронизацию доступа к принадлежащим ему Sink.

`Sink` определяет конечное место назначения сообщения. В библиотеке
предоставлены `FileSink` для записи в файл и `SocketSink` для отправки
сообщений через UDP.

`ILogFormatter` отвечает за преобразование `LogMessage` в строковое
представление и позволяет изменять формат сообщений независимо от способа
их доставки.

Такое разделение позволяет независимо выбирать способ логирования,
место назначения и формат сообщений.

### Logger

Logger является пользовательским интерфейсом для записи сообщений.

Каждый Logger имеет `default level`, который выполняет две функции:

1. определяет минимальный уровень сообщений, принимаемых Logger;
2. используется как уровень сообщения, если он явно не передан в `log()`.

`SingleSinkLogger` владеет одним Sink.

`MultiSinkLogger` может владеть несколькими Sink и отправляет сообщение во все
подходящие получатели.

Logger-ы являются некопируемыми и неперемещаемыми. Владение Sink-объектами
осуществляется через `std::unique_ptr`.

### Sink

Sink определяет конечное место назначения лог-сообщения.

Каждый Sink имеет собственный минимальный уровень логирования. Поэтому
сообщение сначала проходит фильтрацию Logger, а затем фильтрацию конкретного
Sink.

Доступны две реализации:

- `FileSink` — запись сообщений в файл;
- `SocketSink` — отправка сообщений через UDP.

Sink-объекты являются некопируемыми, но могут перемещаться.

### Formatter

Форматирование сообщения отделено от способа его доставки.

Интерфейс `ILogFormatter` позволяет реализовать собственный форматтер и
передать его Sink.

По умолчанию используется `DefaultFormatter`, формирующий сообщения примерно
в следующем виде:

```text
[2026-08-17 14:25:31.123] [Info   ] Application started
[2026-08-17 14:25:32.456] [Warning] Low memory
[2026-08-17 14:25:33.789] [Error  ] Cannot open file
```

---

## Уровни логирования

Библиотека предоставляет три уровня:

```cpp
enum class LogLevel : std::uint8_t {
	Info,
	Warning,
	Error
};
```

Уровни расположены в порядке возрастания важности:

```text
Info < Warning < Error
```

Например, Logger с уровнем `Warning` отбросит сообщение `Info`, но пропустит
`Warning` и `Error`.

Фильтрация выполняется как Logger, так и каждым отдельным Sink.

---

## SingleSinkLogger

`SingleSinkLogger` используется, когда Logger должен работать с одним
получателем.

Например, Logger для записи в файл:

```cpp
#include <SingleSinkLogger.hpp>
#include <FileSink.hpp>

using logger::details::LogLevel;

auto log = logger::SingleSinkLogger::create<logger::sink::FileSink>(
	"logs/application.log",
	LogLevel::Info
);

if (!log || !log->isValid())
	return;

log->info("Application started");
log->warning("Low memory");
log->error("Cannot open configuration file");
```

Также можно использовать общий метод `log()`:

```cpp
log->log("Message", LogLevel::Warning);
```

Если уровень не передан:

```cpp
log->log("Message");
```

будет использован текущий default level Logger.

---

## MultiSinkLogger

`MultiSinkLogger` позволяет отправлять одно сообщение сразу в несколько Sink.

Например, можно одновременно писать сообщения в два файла:

```cpp
#include <MultiSinkLogger.hpp>
#include <FileSink.hpp>

#include <memory>
#include <vector>

using logger::details::LogLevel;

std::vector<logger::BaseLogger::sink_ptr> sinks;

sinks.push_back(
	std::make_unique<logger::sink::FileSink>(
		"logs/application.log",
		LogLevel::Info
	)
);

sinks.push_back(
	std::make_unique<logger::sink::FileSink>(
		"logs/errors.log",
		LogLevel::Error
	)
);

auto log = logger::MultiSinkLogger::create(LogLevel::Info, std::move(sinks));

if (!log || !log->isValid())
	return;

log->info("Application started");
log->error("Fatal error");
```

В данном примере:

```text
application.log → Info, Warning, Error
errors.log      → Error
```

Каждый Sink выполняет собственную фильтрацию независимо от остальных.

---

## UDP-логирование

`SocketSink` позволяет отправлять отформатированные сообщения через UDP.

UDP-транспорт библиотеки является sender-only: сокет не выполняет `bind()`,
поскольку операционная система автоматически выбирает локальный адрес и порт
при отправке.

Пример:

```cpp
#include <SingleSinkLogger.hpp>
#include <SocketSink.hpp>

using logger::details::LogLevel;

auto log = logger::SingleSinkLogger::create<logger::sink::SocketSink>(
	"127.0.0.1",
	8080,
	LogLevel::Info
);

if (!log || !log->isValid())
	return;

log->info("UDP message");
log->error("UDP error message");
```

В качестве адреса также поддерживается:

```text
localhost
```

Адрес `0.0.0.0` не принимается как destination для отправки.

### Особенности UDP

UDP не гарантирует доставку, порядок или отсутствие дублирования датаграмм.
Поэтому `SocketSink` использует best effort подход: ошибка доставки отдельного
лог-сообщения не должна останавливать основную программу.

---

## FileSink

`FileSink` записывает сообщения в текстовый файл в режиме append.

Если родительские директории отсутствуют, Sink пытается создать их
автоматически.

После каждой записи выполняется `flush()`, поэтому новое сообщение сразу
становится доступно в файле.

Пример:

```cpp
auto log = logger::SingleSinkLogger::create<logger::sink::FileSink>(
	"logs/server/application.log",
	LogLevel::Info
);
```

`FileSink` также периодически контролирует размер лог-файла. Проверка является
защитным механизмом, а не строгой гарантией того, что размер файла никогда не
превысит установленный предел.

Файл можно изменить во время работы через соответствующий интерфейс Sink.

---

## Пользовательский Formatter

Для собственного формата логов необходимо реализовать интерфейс
`ILogFormatter`:

```cpp
class MyFormatter : public logger::fmt::ILogFormatter {
public:
	[[nodiscard]]
	std::string makeFormatString(const logger::details::LogMessage& message) const override {
		return message.message_ + '\n';
	}
};
```

После этого formatter можно передать соответствующему Sink через
`std::unique_ptr`.

Если вместо formatter передан `nullptr`, библиотека использует
`DefaultFormatter`.

---

## Потокобезопасность

Logger-ы могут безопасно использоваться как из одного, так и из нескольких
потоков.

`SingleSinkLogger` защищает доступ к принадлежащему ему Sink внутренним
`std::mutex`.

`MultiSinkLogger` аналогично защищает коллекцию Sink и операции записи.

Default level Logger хранится в `std::atomic`, поэтому его получение и
изменение не требуют блокировки Logger.

Sink самостоятельно не предоставляет независимую гарантию потокобезопасности.
При обычном использовании Sink через Logger необходимая синхронизация
обеспечивается Logger-ом.

Например, один Logger может использоваться одновременно несколькими потоками:

```cpp
std::thread first([&] {
	log->info("Message from thread 1");
});

std::thread second([&] {
	log->error("Message from thread 2");
});

first.join();
second.join();
```

---

## Сборка

Проект использует CMake Presets и поддерживает сборку библиотеки как в
статическом, так и в динамическом виде.

При сборке верхнего CMake-проекта собираются все основные компоненты проекта:

- библиотека `LogLib-1`;
- тестовое приложение `LogLib-TestApp-2`;
- приложение статистики `LogLib-StatApp-3`;
- вспомогательное приложение `LogLib-StatApp-3-sender`.

При использовании preset с суффиксом `_with-tests` дополнительно собирается
тестовый executable `LogLib-1-testing`.

Доступные configure presets:

```text
LogLib-static
LogLib-shared
LogLib-static_with-tests
LogLib-shared_with-tests
```

Соответствующие build presets:

```text
build-LogLib-static
build-LogLib-shared
build-LogLib-static_with-tests
build-LogLib-shared_with-tests
```

### Сборка через CMake

Например, для статической сборки всего проекта:

```bash
cmake --preset LogLib-static
cmake --build --preset build-LogLib-static
```

Для динамической сборки:

```bash
cmake --preset LogLib-shared
cmake --build --preset build-LogLib-shared
```

Для статической сборки вместе с тестами:

```bash
cmake --preset LogLib-static_with-tests
cmake --build --preset build-LogLib-static_with-tests
```

Для динамической сборки вместе с тестами:

```bash
cmake --preset LogLib-shared_with-tests
cmake --build --preset build-LogLib-shared_with-tests
```

Build-файлы для каждого preset создаются в отдельной директории:

```text
build/<PRESET_NAME>
```

Например:

```text
build/LogLib-static
build/LogLib-shared
build/LogLib-static_with-tests
build/LogLib-shared_with-tests
```

### Сборка через `build.sh`

Для удобства в корне проекта находится скрипт `build.sh`, который выполняет
configure и build всего проекта для выбранного preset одной командой:

```bash
./build.sh <PRESET_NAME>
```

Например:

```bash
./build.sh LogLib-static_with-tests
```

После успешной сборки скрипт выводит доступные для запуска executable и
соответствующие команды.

Для preset с включенными тестами вывод имеет следующий вид:

```text
Now you can run these binaries:
  ./build/LogLib-static_with-tests/bin/LogLib-TestApp-2 <file1> [<file2>] <level>
  ./build/LogLib-static_with-tests/bin/LogLib-StatApp-3 <ip> <port> <N> <T>
  ./build/LogLib-static_with-tests/bin/LogLib-StatApp-3-sender <ip> <port>

  ./build/LogLib-static_with-tests/bin/LogLib-1-testing
  or
  ctest --test-dir build/LogLib-static_with-tests --output-on-failure
```

Таким образом, первые три команды запускают демонстрационные приложения
проекта, а последние две являются альтернативными способами запуска тестов:
напрямую через тестовый executable или через CTest.

## Тесты

Библиотека содержит набор тестов для проверки основных компонентов и
интегрирована с CTest.

Для сборки библиотеки вместе с тестами необходимо использовать preset,
в котором включена опция тестирования.

После сборки тесты можно запустить через CTest:

```bash
ctest --test-dir build/<PRESET_NAME> --output-on-failure
```

CTest запускает тестовый executable библиотеки и выводит общий результат
выполнения тестов. При падении теста дополнительная информация будет
выведена благодаря параметру `--output-on-failure`.

Тестовый executable также можно запустить напрямую:

```bash
./build/<PRESET_NAME>/bin/LogLib-1-testing
```

При прямом запуске в консоль выводится подробный результат выполнения
отдельных тестов, что удобно для проверки библиотеки и поиска причины
неудачного теста.

---

## Использование в CMake

После подключения библиотеки к проекту executable необходимо слинковать
с target библиотеки:

```cmake
target_link_libraries(MyApplication
	PRIVATE
		LogLib-1
)
```

Требование C++17 распространяется через CMake target библиотеки.

---

## Дополнительные приложения

В проект также входят два демонстрационных приложения:

- `test_app_2` — многопоточное приложение для ввода сообщений и записи
  через библиотеку;
- `stat_app_3` — UDP receiver, собирающий статистику по полученным
  лог-сообщениям.

`stat_app_3` также содержит небольшой `Sender`, использующий `SocketSink`
библиотеки для отправки тестовых сообщений.

Подробные инструкции по их запуску находятся в README соответствующих
приложений.
