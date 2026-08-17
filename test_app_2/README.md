# LogLib TestApp-2

`LogLib-TestApp-2` — консольное приложение для демонстрации работы библиотеки
`LogLib-1`.

Приложение принимает лог-сообщения из стандартного ввода и передает их
библиотеке логирования. Запись сообщений выполняется в отдельном потоке,
поэтому основной поток после добавления сообщения в очередь сразу возвращается
к ожиданию следующего пользовательского ввода.

В зависимости от количества переданных файлов приложение демонстрирует работу
`SingleSinkLogger` или `MultiSinkLogger`.

## Принцип работы

Приложение использует два потока.

Основной поток читает сообщения из `std::cin`, определяет указанный
пользователем уровень логирования и помещает сообщение в общую очередь.

Рабочий поток ожидает появления сообщений с помощью `std::condition_variable`,
извлекает их из очереди и передает Logger.

Доступ к общей очереди синхронизируется с помощью `std::mutex`.

Таким образом, ввод нового сообщения не ожидает завершения файловой записи
предыдущего сообщения.

При завершении приложения рабочий поток обрабатывает оставшиеся в очереди
сообщения, после чего корректно завершается.

## Режимы работы

Приложение поддерживает два режима.

### SingleSinkLogger

Если передан один лог-файл, создается `SingleSinkLogger` с одним `FileSink`.

```text
LogLib-TestApp-2 <file> <level>
```

Например:

```bash
./LogLib-TestApp-2 logs/application.log info
```

Все подходящие по уровню сообщения будут записываться в
`logs/application.log`.

### MultiSinkLogger

Если передано два лог-файла, создается `MultiSinkLogger` с двумя `FileSink`.

```text
LogLib-TestApp-2 <file1> <file2> <level>
```

Например:

```bash
./LogLib-TestApp-2 logs/all.log logs/errors.log info
```

В этом режиме Sink имеют разные минимальные уровни (сделано просто для демонстрации):

```text
file1 -> Info
file2 -> Error
```

Поэтому первый файл используется как общий журнал и принимает сообщения уровней:

```text
Info
Warning
Error
```

Второй файл предназначен только для ошибок и принимает сообщения уровня:

```text
Error
```

При этом `<level>`, переданный через аргументы командной строки, задает
default level самого `MultiSinkLogger`.

Таким образом, итоговая фильтрация сообщения зависит одновременно от уровня
Logger и уровня конкретного Sink.

Например, при запуске:

```bash
./LogLib-TestApp-2 logs/all.log logs/errors.log info
```

и вводе:

```text
info Application started
warning Low memory
error Cannot open configuration file
exit
```

файл `logs/all.log` будет содержать все три сообщения:

```text
Info
Warning
Error
```

а файл `logs/errors.log` будет содержать только:

```text
Error
```

Этот режим демонстрирует независимую фильтрацию сообщений каждым Sink и
возможность `MultiSinkLogger` отправлять одно сообщение сразу в несколько
destination.

## Уровни логирования

В качестве `<level>` поддерживаются:

```text
info
warning
error
```

Переданный уровень используется как default level Logger.

В режиме `SingleSinkLogger` этот же уровень используется как минимальный
уровень единственного `FileSink`.

В режиме `MultiSinkLogger` уровни Sink задаются отдельно:

```text
первый FileSink  -> Info
второй FileSink  -> Error
```

Поэтому сообщение сначала проходит фильтрацию самого Logger, после чего
каждый Sink независимо применяет собственный минимальный уровень.

## Формат ввода

После запуска приложение ожидает сообщения из стандартного ввода.

Сообщение можно ввести без явного уровня:

```text
Application started
```

В таком случае используется default level Logger, переданный при запуске
приложения.

Уровень сообщения также можно указать явно первым словом:

```text
info Application started
warning Low memory
error Cannot open file
```

Если первое слово не является одним из поддерживаемых уровней, вся введенная
строка рассматривается как обычное сообщение и записывается с default level.

Пустые строки игнорируются.

Для завершения приложения необходимо ввести:

```text
exit
```

## Пример использования

Запустим приложение с уровнем `info`:

```bash
./LogLib-TestApp-2 application.log info
```

После запуска можно ввести:

```text
Application started
info User connected
warning Low memory
error Cannot open configuration file
exit
```

В `application.log` будут записаны все четыре сообщения.

При использовании `DefaultFormatter` содержимое файла будет иметь примерно
следующий вид:

```text
[2026-08-16 14:30:10.123] [Info   ] Application started
[2026-08-16 14:30:12.456] [Info   ] User connected
[2026-08-16 14:30:15.789] [Warning] Low memory
[2026-08-16 14:30:18.012] [Error  ] Cannot open configuration file
```

## Пример MultiSinkLogger

Для проверки записи сразу в два файла:

```bash
./LogLib-TestApp-2 first.log second.log info
```

После ввода:

```text
info First message
warning Second message
error Third message
exit
```

одинаковые лог-сообщения будут записаны в:

```text
first.log
second.log
```

Этот режим демонстрирует передачу одного сообщения нескольким Sink через
`MultiSinkLogger`.

## Сборка и запуск из основного проекта

`LogLib-TestApp-2` собирается вместе с остальными компонентами проекта.

Например:

```bash
./build.sh LogLib-static
```

После сборки приложение можно запустить командой:

```bash
./build/LogLib-static/bin/LogLib-TestApp-2 <file1> [<file2>] <level>
```

Например:

```bash
./build/LogLib-static/bin/LogLib-TestApp-2 logs/application.log info
```

или для двух файлов:

```bash
./build/LogLib-static/bin/LogLib-TestApp-2 logs/first.log logs/second.log info
```

Также приложение доступно в сборках с тестами и в shared-конфигурациях.
Путь к executable соответствует выбранному preset:

```text
./build/<PRESET_NAME>/bin/LogLib-TestApp-2
```
