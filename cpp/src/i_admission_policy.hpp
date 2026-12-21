#pragma once

#include "base_course.hpp"
#include "i_enrollable.hpp"
#include <string>

namespace deanery
{

// Интерфейс объекта поведения: правила допуска к записи.
class IAdmissionPolicy
{
public:
    virtual ~IAdmissionPolicy() = default;

    // Бросает EnrollmentError, если записывать нельзя
    virtual void Check(const IEnrollable& who, const BaseCourse& course) const = 0;
    [[nodiscard]] virtual std::string Name() const = 0;
};

} // namespace deanery
