#include "enrollment.hpp"
#include "errors.hpp"
#include <iostream>
#include <utility>

namespace deanery
{

Enrollment::Enrollment(const std::shared_ptr<IEnrollable>& enrollee, const std::shared_ptr<BaseCourse>& course,
                       std::unique_ptr<IAdmissionPolicy> policy)
    : m_enrollee{ enrollee }
    , m_course{ course }
    , m_policy{ std::move(policy) }
{
}

Enrollment::~Enrollment() noexcept
{
    // При уничтожении агрегатора заявитель и курс не удаляются.
    std::cout << "[Деструктор] Запись удалена.\n";
}

void Enrollment::SetPolicy(std::unique_ptr<IAdmissionPolicy> policy)
{
    m_policy = std::move(policy);
    std::cout << "Политика допуска заменена на «" << m_policy->Name() << "».\n";
}

void Enrollment::Process()
{
    const auto enrollee = m_enrollee.lock();
    const auto course = m_course.lock();
    if (!enrollee) {
        throw ExpiredObjectError{ "Заявитель" };
    }
    if (!course) {
        throw ExpiredObjectError{ "Курс" };
    }

    m_policy->Check(*enrollee, *course);
    course->EnrollHeads(enrollee->HeadCount());
    m_status = EnrollmentStatus::Approved;
    std::cout << "Успех: " << enrollee->EnrolleeName() << " записан(а) на курс " << course->GetTitle()
              << " [политика: " << m_policy->Name() << "].\n";
}

} // namespace deanery
