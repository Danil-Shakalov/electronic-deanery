#pragma once

#include "gradebook.hpp"
#include <cstdint>
#include <string>
#include <string_view>

namespace deanery
{

class Student
{
private:
    std::uint64_t m_id{};
    std::string m_fullName{};
    bool m_hasDebt{ false };

    // Композиция: зачётка создаётся и умирает вместе со студентом (поле по значению)
    Gradebook m_gradebook;

public:
    Student() = delete;
    Student(std::uint64_t id, std::string_view name, std::string gradebookNum, bool hasDebt = false);

    Student(const Student&)            = delete;
    Student(Student&&)                 = delete;
    Student& operator=(const Student&) = delete;
    Student& operator=(Student&&)      = delete;

    ~Student();

    [[nodiscard]] std::uint64_t GetId() const { return m_id; }
    [[nodiscard]] std::string_view GetName() const { return m_fullName; }
    [[nodiscard]] bool HasDebt() const { return m_hasDebt; }
    [[nodiscard]] const Gradebook& GetGradebook() const { return m_gradebook; }

    void TransferToNextCourse();
};

} // namespace deanery
