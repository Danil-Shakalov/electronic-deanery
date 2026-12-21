#pragma once

#include "i_admission_policy.hpp"

namespace deanery
{

// Строгая политика: должников не записываем.
class StrictPolicy final : public IAdmissionPolicy
{
public:
    void Check(const IEnrollable& who, const BaseCourse& course) const override;
    [[nodiscard]] std::string Name() const override { return "строгая"; }
};

// Мягкая политика: деканат разрешил записывать должников, мест это не отменяет.
class LenientPolicy final : public IAdmissionPolicy
{
public:
    void Check(const IEnrollable& who, const BaseCourse& course) const override;
    [[nodiscard]] std::string Name() const override { return "мягкая"; }
};

} // namespace deanery
