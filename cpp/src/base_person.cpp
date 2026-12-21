#include "base_person.hpp"
#include <iostream>

namespace deanery
{

namespace
{

// Длина первого символа в UTF-8 (кириллица занимает 2 байта)
std::size_t FirstLetterLength(const std::string& text, std::size_t pos)
{
    const auto lead = static_cast<unsigned char>(text[pos]);
    if (lead >= 0xF0) {
        return 4;
    }
    if (lead >= 0xE0) {
        return 3;
    }
    if (lead >= 0xC0) {
        return 2;
    }
    return 1;
}

} // namespace

BasePerson::BasePerson(std::uint64_t id, std::string_view fullName)
    : m_id{ id }
    , m_fullName{ fullName }
{
    std::cout << "[Конструктор] BasePerson " << m_fullName << "\n";
}

BasePerson::~BasePerson() noexcept
{
    std::cout << "[Деструктор] BasePerson " << m_fullName << "\n";
}

std::string BasePerson::ShortName() const
{
    const auto firstSpace = m_fullName.find(' ');
    if (firstSpace == std::string::npos) {
        return m_fullName; // имя из одного слова
    }
    std::string result = m_fullName.substr(0, firstSpace); // фамилия
    std::size_t pos = firstSpace + 1;
    while (pos < m_fullName.size()) {
        const std::size_t length = FirstLetterLength(m_fullName, pos);
        result += (result.find('.') == std::string::npos ? " " : "") + m_fullName.substr(pos, length) + ".";
        const auto nextSpace = m_fullName.find(' ', pos);
        if (nextSpace == std::string::npos) {
            break;
        }
        pos = nextSpace + 1;
    }
    return result;
}

std::string BasePerson::Describe() const
{
    return Role() + " #" + std::to_string(m_id) + " " + m_fullName;
}

} // namespace deanery
