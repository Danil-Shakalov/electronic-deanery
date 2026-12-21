#pragma once

#include <concepts>
#include <span>

namespace deanery
{

// Концепт: число, но не bool
template <typename T>
concept Numeric = (std::integral<T> || std::floating_point<T>) && !std::same_as<T, bool>;

// Шаблонная функция вне класса: средняя оценка. Строки и bool не принимаются на этапе компиляции.
template <Numeric T>
double AverageScore(std::span<const T> scores)
{
    if (scores.empty()) {
        return 0.0;
    }
    double sum = 0.0;
    for (const T& score : scores) {
        sum += static_cast<double>(score);
    }
    return sum / static_cast<double>(scores.size());
}

} // namespace deanery
