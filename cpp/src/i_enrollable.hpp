#pragma once

#include <string>

namespace deanery
{

// Интерфейс «можно записать на курс». Только чисто виртуальные методы и виртуальный деструктор.
class IEnrollable
{
public:
    virtual ~IEnrollable() = default;

    [[nodiscard]] virtual std::string EnrolleeName() const = 0;
    [[nodiscard]] virtual int HeadCount() const = 0; // сколько мест займёт запись
    [[nodiscard]] virtual bool HasDebt() const = 0;
};

} // namespace deanery
