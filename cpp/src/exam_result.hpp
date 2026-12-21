#pragma once

#include <string>
#include <variant>

namespace deanery
{

// Итог экзамена бывает одного из трёх видов
struct Score
{
    int points; // оценка 2..5
};

struct PassFail
{
    bool passed; // зачёт / незачёт
};

struct Absent
{
}; // неявка

using ExamResult = std::variant<Score, PassFail, Absent>;

// Вспомогательный тип для std::visit: собирает несколько лямбд в один вызываемый объект
template <typename... Ts>
struct Overloaded : Ts...
{
    using Ts::operator()...;
};
template <typename... Ts>
Overloaded(Ts...) -> Overloaded<Ts...>;

// Есть ли долг по этому итогу
[[nodiscard]] inline bool IsDebt(const ExamResult& result)
{
    return std::visit(
        Overloaded{
            [](const Score& score) { return score.points < 3; },
            [](const PassFail& passFail) { return !passFail.passed; },
            [](const Absent&) { return true; },
        },
        result);
}

[[nodiscard]] inline std::string DescribeResult(const ExamResult& result)
{
    return std::visit(
        Overloaded{
            [](const Score& score) { return "оценка " + std::to_string(score.points); },
            [](const PassFail& passFail) { return std::string{ passFail.passed ? "зачёт" : "незачёт" }; },
            [](const Absent&) { return std::string{ "неявка" }; },
        },
        result);
}

} // namespace deanery
