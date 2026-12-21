#pragma once

#include "course.hpp"
#include "student.hpp"
#include <memory>

namespace deanery
{

class Enrollment
{
private:
    // Агрегация: запись не владеет студентом и курсом, а лишь наблюдает за ними.
    // weak_ptr не продлевает жизнь объекта.
    std::weak_ptr<Student> m_student;
    std::weak_ptr<Course> m_course;

public:
    Enrollment() = delete;
    Enrollment(const std::shared_ptr<Student>& student, const std::shared_ptr<Course>& course);

    ~Enrollment();

    // Проверяет правила из задания 2. Возвращает true, если запись состоялась.
    bool ProcessEnrollment();

    [[nodiscard]] bool IsStudentAlive() const { return !m_student.expired(); }
    [[nodiscard]] bool IsCourseAlive() const { return !m_course.expired(); }
};

} // namespace deanery
