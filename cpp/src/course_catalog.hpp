#pragma once

#include "base_course.hpp"
#include "credits.hpp"
#include <concepts>
#include <memory>
#include <string>
#include <vector>

namespace deanery
{

// Шаблонный класс: каталог курсов одного вида. Тип обязан быть наследником BaseCourse.
template <std::derived_from<BaseCourse> TCourse>
class CourseCatalog
{
private:
    std::string m_name{};
    std::vector<std::shared_ptr<TCourse>> m_courses{};

public:
    explicit CourseCatalog(std::string name)
        : m_name{ std::move(name) }
    {
    }

    // Нешаблонные методы
    void Add(std::shared_ptr<TCourse> course) { m_courses.push_back(std::move(course)); }
    [[nodiscard]] std::size_t Size() const { return m_courses.size(); }
    [[nodiscard]] const std::string& GetName() const { return m_name; }

    [[nodiscard]] Credits TotalCredits() const
    {
        Credits total;
        for (const auto& course : m_courses) {
            total += Credits{ course->GetCredits() };
        }
        return total;
    }

    // Шаблонный метод: свой параметр шаблона Predicate, помимо TCourse
    template <typename Predicate>
    [[nodiscard]] std::vector<std::shared_ptr<TCourse>> Select(Predicate predicate) const
    {
        std::vector<std::shared_ptr<TCourse>> result;
        for (const auto& course : m_courses) {
            if (predicate(*course)) {
                result.push_back(course);
            }
        }
        return result;
    }
};

} // namespace deanery
