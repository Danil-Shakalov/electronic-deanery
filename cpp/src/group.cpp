#include "group.hpp"
#include <algorithm>

namespace deanery
{

Group::Group(std::string name, std::shared_ptr<Room> room)
    : m_name{ std::move(name) }
    , m_room{ std::move(room) }
{
}

std::string Group::Describe() const
{
    return "Группа " + m_name + ", студентов: " + std::to_string(m_students.size()) + ", аудитория "
        + m_room->GetNumber() + " (мест " + std::to_string(m_room->GetCapacity()) + ")";
}

bool Group::HasDebt() const
{
    return std::any_of(m_students.begin(), m_students.end(), [](const auto& student) { return student->HasDebt(); });
}

} // namespace deanery
