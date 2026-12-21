#pragma once

#include "base_person.hpp"
#include "credits.hpp"
#include "gradebook.hpp"
#include "i_enrollable.hpp"

namespace deanery
{

// Множественное наследование: абстрактный класс BasePerson и интерфейс IEnrollable
class Student : public BasePerson, public IEnrollable
{
private:
    bool m_hasDebt{ false };
    Gradebook m_gradebook; // композиция: поле по значению
    Credits m_load{};      // учебная нагрузка студента

public:
    Student(std::uint64_t id, std::string_view fullName, std::string gradebookNumber, bool hasDebt = false);
    ~Student() noexcept override;

    [[nodiscard]] bool HasDebt() const override { return m_hasDebt; }
    [[nodiscard]] std::string EnrolleeName() const override { return m_fullName; }
    [[nodiscard]] int HeadCount() const override { return 1; }
    // Скрывает BasePerson::Title(): не virtual, поэтому работает раннее связывание
    [[nodiscard]] std::string Title() const { return "Студент"; }
    void SetDebt(bool hasDebt) { m_hasDebt = hasDebt; }
    [[nodiscard]] const Gradebook& GetGradebook() const { return m_gradebook; }

    // Бросает DebtError, если у студента долг
    [[nodiscard]] const Credits& GetLoad() const { return m_load; }
    void AddLoad(const Credits& credits) { m_load += credits; } // составной оператор
    void TransferToNextCourse();

    [[nodiscard]] std::string Role() const override { return "Студент"; }
    [[nodiscard]] std::unique_ptr<BasePerson> Clone() const override;
    // Дополняет описание базового класса
    [[nodiscard]] std::string Describe() const override;
};

} // namespace deanery
