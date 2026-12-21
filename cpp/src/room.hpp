#pragma once

#include <string>

namespace deanery
{

// Аудитория. Одну аудиторию могут делить несколько групп.
class Room
{
private:
    std::string m_number{};
    int m_capacity{ 0 };

public:
    Room(std::string number, int capacity)
        : m_number{ std::move(number) }
        , m_capacity{ capacity }
    {
    }

    [[nodiscard]] const std::string& GetNumber() const { return m_number; }
    [[nodiscard]] int GetCapacity() const { return m_capacity; }
    void SetCapacity(int capacity) { m_capacity = capacity; }
};

} // namespace deanery
