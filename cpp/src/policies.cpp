#include "policies.hpp"
#include "errors.hpp"
#include <iostream>

namespace deanery
{

void StrictPolicy::Check(const IEnrollable& who, const BaseCourse& course) const
{
    if (who.HasDebt()) {
        throw DebtError{ who.EnrolleeName() };
    }
    if (!course.HasFreeSeats(who.HeadCount())) {
        throw NoSeatsError{ course.GetTitle() };
    }
}

void LenientPolicy::Check(const IEnrollable& who, const BaseCourse& course) const
{
    if (who.HasDebt()) {
        std::cout << "Предупреждение: у " << who.EnrolleeName() << " долг, но мягкая политика разрешает запись.\n";
    }
    if (!course.HasFreeSeats(who.HeadCount())) {
        throw NoSeatsError{ course.GetTitle() };
    }
}

} // namespace deanery
