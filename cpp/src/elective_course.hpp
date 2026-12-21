#pragma once

#include "base_course.hpp"

namespace deanery
{

// Элективная дисциплина по выбору. Наследовать дальше смысла нет.
class ElectiveCourse final : public BaseCourse
{
public:
    ElectiveCourse(std::string_view title, int credits, int maxSeats);
    ~ElectiveCourse() noexcept override;

    [[nodiscard]] std::string Kind() const override { return "Элективная"; }
    [[nodiscard]] bool CanBeDropped() const override { return true; }
    [[nodiscard]] std::unique_ptr<BaseCourse> Clone() const override;

    // Полностью заменяет описание базового класса: BaseCourse::Describe() не вызывается
    [[nodiscard]] std::string Describe() const override;
};

} // namespace deanery
