#include "enrollment.hpp"
#include <iostream>

namespace deanery
{

Enrollment::Enrollment(const std::shared_ptr<Student>& student, const std::shared_ptr<BaseCourse>& course)
    : m_student{ student }
    , m_course{ course }
{
}

Enrollment::~Enrollment()
{
    // При уничтожении агрегатора студент и курс не удаляются.
    std::cout << "[Деструктор] Запись на курс удалена.\n";
}

bool Enrollment::ProcessEnrollment()
{
    // lock() даёт временный shared_ptr или пустой указатель, если объект уже уничтожен
    const auto student = m_student.lock();
    const auto course = m_course.lock();
    if (!student || !course) {
        std::cout << "Отказ: студент или курс уже не существует.\n";
        return false;
    }

    if (student->HasDebt()) {
        std::cout << "Отказ: Студент " << student->GetName() << " не может быть записан (есть задолженность).\n";
        return false;
    }

    if (!course->HasFreeSeats()) {
        std::cout << "Отказ: На курс " << course->GetTitle() << " нет свободных мест.\n";
        return false;
    }

    course->EnrollStudent();
    std::cout << "Успех: Студент " << student->GetName() << " записан на курс " << course->GetTitle() << ".\n";
    return true;
}

} // namespace deanery
