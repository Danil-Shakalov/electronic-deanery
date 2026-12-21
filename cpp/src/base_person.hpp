#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>

namespace deanery
{

// Абстрактный базовый класс: человек в деканате (студент или преподаватель).
class BasePerson
{
private:
    std::uint64_t m_id{};

protected:
    // protected: имя нужно наследникам для описаний, остальной код читает его через GetName()
    std::string m_fullName{};

public:
    BasePerson(std::uint64_t id, std::string_view fullName);
    BasePerson(const BasePerson&)            = default;
    BasePerson(BasePerson&&) noexcept        = default;
    BasePerson& operator=(const BasePerson&) = default;
    BasePerson& operator=(BasePerson&&) noexcept = default;
    virtual ~BasePerson() noexcept; // виртуальный деструктор

    [[nodiscard]] std::uint64_t GetId() const { return m_id; }
    [[nodiscard]] const std::string& GetName() const { return m_fullName; }

    // Работа со строками: «Иванов Иван Иванович» -> «Иванов И.И.»
    [[nodiscard]] std::string ShortName() const;

    // Невиртуальный метод: раннее связывание, версия выбирается по типу ссылки
    [[nodiscard]] std::string Title() const { return "Человек"; }

    [[nodiscard]] virtual std::string Role() const = 0;
    [[nodiscard]] virtual std::unique_ptr<BasePerson> Clone() const = 0;
    [[nodiscard]] virtual std::string Describe() const;
};

} // namespace deanery
