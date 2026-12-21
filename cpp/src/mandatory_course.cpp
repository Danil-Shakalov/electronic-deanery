#include "mandatory_course.hpp"
#include <iostream>

namespace deanery
{

MandatoryCourse::MandatoryCourse(std::string_view title, int credits, int maxSeats)
    : BaseCourse{ title, credits, maxSeats } // конструктор базового класса — в списке инициализации
{
    std::cout << "[Конструктор] MandatoryCourse «" << m_title << "»\n";
}

MandatoryCourse::~MandatoryCourse() noexcept
{
    std::cout << "[Деструктор] MandatoryCourse «" << m_title << "»\n";
}

std::unique_ptr<BaseCourse> MandatoryCourse::Clone() const
{
    return std::make_unique<MandatoryCourse>(*this); // копирующий конструктор делает глубокую копию
}

std::string MandatoryCourse::Describe() const
{
    return BaseCourse::Describe() + "; " + Kind() + ", отказаться нельзя";
}

} // namespace deanery
