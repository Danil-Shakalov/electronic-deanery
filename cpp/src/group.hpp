#pragma once

#include "i_enrollable.hpp"
#include "room.hpp"
#include "student.hpp"
#include <memory>
#include <string>
#include <vector>

namespace deanery
{

// Учебная группа: записывается на курс целиком. Копия делит аудиторию и студентов с оригиналом.
class Group : public IEnrollable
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
    // Перегрузка поиска: по номеру и по фамилии
    [[nodiscard]] std::shared_ptr<Student> Find(std::uint64_t id) const;
    [[nodiscard]] std::shared_ptr<Student> Find(const std::string& surname) const;
    [[nodiscard]] std::string Describe() const;

    [[nodiscard]] std::string EnrolleeName() const override { return "группа " + m_name; }
    [[nodiscard]] int HeadCount() const override { return static_cast<int>(m_students.size()); }
    [[nodiscard]] bool HasDebt() const override;
};

} // namespace deanery
