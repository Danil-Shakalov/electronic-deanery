#pragma once

#include "base_person.hpp"
#include "gradebook.hpp"

namespace deanery
{

class Student : public BasePerson
{
private:
    bool m_hasDebt{ false };
    Gradebook m_gradebook; // композиция: поле по значению

public:
    Student(std::uint64_t id, std::string_view fullName, std::string gradebookNumber, bool hasDebt = false);
    ~Student() override;

    [[nodiscard]] bool HasDebt() const { return m_hasDebt; }
    void SetDebt(bool hasDebt) { m_hasDebt = hasDebt; }
    [[nodiscard]] const Gradebook& GetGradebook() const { return m_gradebook; }

    void TransferToNextCourse();

    [[nodiscard]] std::string Role() const override { return "Студент"; }
    [[nodiscard]] std::unique_ptr<BasePerson> Clone() const override;
    // Дополняет описание базового класса
    [[nodiscard]] std::string Describe() const override;
};

} // namespace deanery
