#pragma once

#include "base_course.hpp"
#include "exam_result.hpp"
#include <functional>
#include <list>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace deanery
{

// Деканат хранит курсы, очередь ожидания и результаты экзаменов в стандартных контейнерах.
class Deanery
{
public:
    // Правило видимости курса хранится в поле std::function и меняется во время работы
    using CourseRule = std::function<bool(const BaseCourse&)>;

private:
    std::vector<std::unique_ptr<BaseCourse>> m_courses{}; // курсы разных видов, доступ по номеру
    std::list<std::string> m_waitlist{};                  // очередь ожидания: частое удаление из середины
    std::map<std::string, ExamResult> m_results{};        // результаты по фамилии: быстрый поиск по ключу
    CourseRule m_visibleRule{};
    int m_checkedCount{ 0 };

public:
    Deanery();

    void AddCourse(std::unique_ptr<BaseCourse> course) { m_courses.push_back(std::move(course)); }
    void AddToWaitlist(std::string name) { m_waitlist.push_back(std::move(name)); }
    void SetResult(const std::string& name, ExamResult result) { m_results[name] = result; }

    [[nodiscard]] std::vector<std::unique_ptr<BaseCourse>>& Courses() { return m_courses; }
    [[nodiscard]] const std::vector<std::unique_ptr<BaseCourse>>& Courses() const { return m_courses; }
    [[nodiscard]] std::list<std::string>& Waitlist() { return m_waitlist; }
    [[nodiscard]] const std::map<std::string, ExamResult>& Results() const { return m_results; }

    void SetVisibleRule(CourseRule rule) { m_visibleRule = std::move(rule); }
    // Сколько курсов проходит текущее правило. Лямбда захватывает this, чтобы менять поле класса.
    [[nodiscard]] int CountVisible();
    [[nodiscard]] int GetCheckedCount() const { return m_checkedCount; }
};

} // namespace deanery
