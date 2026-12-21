#include "deanery.hpp"
#include <algorithm>

namespace deanery
{

Deanery::Deanery()
    : m_visibleRule{ [](const BaseCourse&) { return true; } } // по умолчанию видны все курсы
{
}

int Deanery::CountVisible()
{
    // [this]: лямбда меняет m_checkedCount и читает m_visibleRule
    const auto visible = [this](const std::unique_ptr<BaseCourse>& course) {
        ++m_checkedCount;
        return m_visibleRule(*course);
    };
    return static_cast<int>(std::count_if(m_courses.begin(), m_courses.end(), visible));
}

} // namespace deanery
