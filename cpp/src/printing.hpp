#pragma once

#include "base_course.hpp"
#include "base_person.hpp"
#include <ostream>

namespace deanery
{

// Вывод через ссылку на абстрактный класс: виртуальный Describe() даёт описание настоящего типа
inline std::ostream& operator<<(std::ostream& out, const BasePerson& person)
{
    return out << person.Describe();
}

inline std::ostream& operator<<(std::ostream& out, const BaseCourse& course)
{
    return out << course.Describe();
}

} // namespace deanery
