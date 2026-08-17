#pragma once

namespace logger::utils {

/**
 * @class NonCopyable
 * @brief Вспомогательный базовый класс, запрещающий копирование объектов.
 *
 * Наследование от данного класса удаляет copy constructor и copy assignment,
 * при этом оставляя возможность перемещения объекта.
 *
 * Используется классами библиотеки, владеющими уникальными ресурсами
 * или состоянием, которое не должно неявно копироваться.
 */
class NonCopyable {
protected:
	NonCopyable() = default;
	~NonCopyable() = default;

public:
	NonCopyable(const NonCopyable&) = delete;
	NonCopyable& operator=(const NonCopyable&) = delete;

	NonCopyable(NonCopyable&&) noexcept = default;
	NonCopyable& operator=(NonCopyable&&) noexcept = default;
};
} // namespace logger::utils
