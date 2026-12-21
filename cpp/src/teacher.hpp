#pragma once

#include "base_course.hpp"
#include "base_person.hpp"
#include <vector>

namespace deanery
{

// Преподаватель. Дальше наследовать не нужно.
class Teacher final : public BasePerson
{
private:
    std::vector<std::string> m_courseTitles{};

public:
    Teacher(std::uint64_t id, std::string_view fullName);
    ~Teacher() noexcept override;

    // Курс сам передаёт себя преподавателю через this (см. BaseCourse::AssignTo)
    // Перегрузка: один метод с разными параметрами. Версию выбирает компилятор при компиляции.
    void TakeCourse(const BaseCourse& course);
    void TakeCourse(std::string_view title);
    [[nodiscard]] std::size_t GetCourseCount() const { return m_courseTitles.size(); }

    [[nodiscard]] std::string Role() const override { return "Преподаватель"; }
    [[nodiscard]] std::unique_ptr<BasePerson> Clone() const override;
    // Заменяет описание базового класса целиком
    [[nodiscard]] std::string Describe() const override;
};

} // namespace deanery
