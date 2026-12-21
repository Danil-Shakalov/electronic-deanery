#pragma once

#include "base_course.hpp"

namespace deanery
{

// Обязательная дисциплина: от неё нельзя отказаться.
class MandatoryCourse : public BaseCourse
{
public:
    MandatoryCourse(std::string_view title, int credits, int maxSeats);
    ~MandatoryCourse() noexcept override;

    [[nodiscard]] std::string Kind() const override { return "Обязательная"; }
    [[nodiscard]] bool CanBeDropped() const override { return false; }
    [[nodiscard]] std::unique_ptr<BaseCourse> Clone() const override;

    // Дополняет описание базового класса: вызывает BaseCourse::Describe()
    [[nodiscard]] std::string Describe() const override;
};

} // namespace deanery
