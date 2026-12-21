#include "teacher.hpp"
#include <iostream>

namespace deanery
{

Teacher::Teacher(std::uint64_t id, std::string_view fullName)
    : BasePerson{ id, fullName }
{
    std::cout << "[Конструктор] Teacher " << m_fullName << "\n";
}

Teacher::~Teacher() noexcept
{
    std::cout << "[Деструктор] Teacher " << m_fullName << "\n";
}

void Teacher::TakeCourse(const BaseCourse& course)
{
    m_courseTitles.push_back(course.GetTitle());
}

void Teacher::TakeCourse(std::string_view title)
{
    m_courseTitles.emplace_back(title);
}

std::unique_ptr<BasePerson> Teacher::Clone() const
{
    return std::make_unique<Teacher>(*this);
}

std::string Teacher::Describe() const
{
    std::string text = "Преподаватель " + ShortName() + ", ведёт курсов: " + std::to_string(m_courseTitles.size());
    for (const auto& title : m_courseTitles) {
        text += " [" + title + "]";
    }
    return text;
}

} // namespace deanery
