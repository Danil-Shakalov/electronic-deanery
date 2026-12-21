#pragma once

#include "base_course.hpp"
#include "student.hpp"
#include <memory>

namespace deanery
{

// Запись на курс. Агрегация: студента и курс не создаёт и не удаляет.
class Enrollment
{
private:
    std::weak_ptr<Student> m_student;
    std::weak_ptr<BaseCourse> m_course;

public:
    Enrollment() = delete;
    Enrollment(const std::shared_ptr<Student>& student, const std::shared_ptr<BaseCourse>& course);
    ~Enrollment();

    bool ProcessEnrollment();
};

} // namespace deanery
