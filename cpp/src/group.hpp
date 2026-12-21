#pragma once

#include "room.hpp"
#include "student.hpp"
#include <memory>
#include <string>
#include <vector>

namespace deanery
{

// Учебная группа. Копия группы делится аудиторией и студентами с оригиналом (поверхностная копия).
// Собственные копирование и деструктор не нужны: правило нуля.
class Group
{
private:
    std::string m_name{};
    std::shared_ptr<Room> m_room{};
    std::vector<std::shared_ptr<Student>> m_students{};

public:
    Group(std::string name, std::shared_ptr<Room> room);

    void AddStudent(std::shared_ptr<Student> student) { m_students.push_back(std::move(student)); }
    [[nodiscard]] const std::string& GetName() const { return m_name; }
    void Rename(std::string name) { m_name = std::move(name); }
    [[nodiscard]] const std::shared_ptr<Room>& GetRoom() const { return m_room; }
    [[nodiscard]] std::size_t GetSize() const { return m_students.size(); }
    [[nodiscard]] std::string Describe() const;
};

} // namespace deanery
