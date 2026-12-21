#pragma once

#include <compare>
#include <iosfwd>

namespace deanery
{

// Зачётные единицы (нагрузка). Значимый класс: для него имеют смысл + , * , == , <=>.
class Credits
{
private:
    int m_value{ 0 };

public:
    constexpr Credits() = default;
    constexpr explicit Credits(int value)
        : m_value{ value }
    {
    }

    [[nodiscard]] constexpr int Value() const { return m_value; }

    // Сравнение: == и <=> определены согласованно (оба по m_value)
    constexpr bool operator==(const Credits& other) const = default;
    constexpr auto operator<=>(const Credits& other) const = default;

    // Составные операторы — методы класса, меняют объект
    constexpr Credits& operator+=(const Credits& other)
    {
        m_value += other.m_value;
        return *this;
    }

    constexpr Credits& operator*=(int times)
    {
        m_value *= times;
        return *this;
    }

    // Обычные операторы выражены через составные
    [[nodiscard]] friend constexpr Credits operator+(Credits left, const Credits& right) { return left += right; }
    [[nodiscard]] friend constexpr Credits operator*(Credits left, int times) { return left *= times; }

    // Дружественная функция: читает закрытое поле m_value
    friend std::ostream& operator<<(std::ostream& out, const Credits& credits);
};

} // namespace deanery
