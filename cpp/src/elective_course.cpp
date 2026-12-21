#include "elective_course.hpp"
#include <iostream>

namespace deanery
{

ElectiveCourse::ElectiveCourse(std::string_view title, int credits, int maxSeats)
    : BaseCourse{ title, credits, maxSeats }
{
    std::cout << "[Конструктор] ElectiveCourse «" << m_title << "»\n";
}

ElectiveCourse::~ElectiveCourse() noexcept
{
    std::cout << "[Деструктор] ElectiveCourse «" << m_title << "»\n";
}

std::unique_ptr<BaseCourse> ElectiveCourse::Clone() const
{
    return std::make_unique<ElectiveCourse>(*this);
}

std::string ElectiveCourse::Describe() const
{
    return Kind() + " дисциплина «" + m_title + "» (по выбору, " + std::to_string(m_credits) + " з.е.)";
}

} // namespace deanery
