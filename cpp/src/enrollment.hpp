#pragma once

#include "base_course.hpp"
#include "i_admission_policy.hpp"
#include "i_enrollable.hpp"
#include <memory>

namespace deanery
{

enum class EnrollmentStatus
{
    Submitted, // подана
    Approved   // одобрена
};

// Запись на курс. Агрегация: заявителя и курс не создаёт и не удаляет.
// Поведение допуска — объект поведения IAdmissionPolicy (динамическое конфигурирование).
class Enrollment
{
private:
    std::weak_ptr<IEnrollable> m_enrollee;
    std::weak_ptr<BaseCourse> m_course;
    std::unique_ptr<IAdmissionPolicy> m_policy;
    EnrollmentStatus m_status{ EnrollmentStatus::Submitted };

public:
    Enrollment() = delete;
    Enrollment(const std::shared_ptr<IEnrollable>& enrollee, const std::shared_ptr<BaseCourse>& course,
               std::unique_ptr<IAdmissionPolicy> policy);
    ~Enrollment() noexcept;

    // Подменяет объект поведения во время работы программы
    void SetPolicy(std::unique_ptr<IAdmissionPolicy> policy);
    [[nodiscard]] EnrollmentStatus GetStatus() const { return m_status; }

    // Бросает EnrollmentError при нарушении правила
    void Process();
};

} // namespace deanery
