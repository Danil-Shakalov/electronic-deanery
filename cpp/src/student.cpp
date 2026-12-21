#include "student.hpp"
#include <iostream>

namespace deanery
{

Student::Student(std::uint64_t id, std::string_view fullName, std::string gradebookNumber, bool hasDebt)
    : BasePerson{ id, fullName }
    , m_hasDebt{ hasDebt }
    , m_gradebook{ std::move(gradebookNumber), 1 }
{
    std::cout << "[Конструктор] Student " << m_fullName << "\n";
}

Student::~Student()
{
    std::cout << "[Деструктор] Student " << m_fullName << "\n";
}

void Student::TransferToNextCourse()
{
    if (m_hasDebt) {
        std::cout << "Отказ: " << m_fullName << " имеет задолженность, перевод невозможен.\n";
        return;
    }
    m_gradebook.AdvanceSemester();
    std::cout << m_fullName << " переведён. Текущий семестр: " << m_gradebook.GetSemester() << "\n";
}

std::unique_ptr<BasePerson> Student::Clone() const
{
    return std::make_unique<Student>(*this);
}

std::string Student::Describe() const
{
    return BasePerson::Describe() + ", зачётка " + m_gradebook.GetNumber() + ", семестр "
        + std::to_string(m_gradebook.GetSemester()) + (m_hasDebt ? ", есть долг" : "");
}

} // namespace deanery
