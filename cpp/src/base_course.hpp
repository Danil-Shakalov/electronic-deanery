#pragma once

#include "syllabus.hpp"
#include <memory>
#include <string>
#include <string_view>

namespace deanery
{

class Teacher;

// Абстрактный базовый класс учебных курсов.
class BaseCourse
{
private:
    static inline int s_createdCount{ 0 }; // статическое поле: сколько курсов создано

    int m_code{ 0 }; // инвентарный номер, выдаётся генератором
    int m_maxSeats{ 0 };
    int m_enrolledCount{ 0 };
    std::unique_ptr<Syllabus> m_syllabus{}; // вложенный объект, глубокое копирование

protected:
    // protected: нужны наследникам для своих описаний, но не должны быть доступны остальному коду
    std::string m_title{};
    int m_credits{ 0 };

    static int NextCode() { return ++s_createdCount; } // статический метод: генератор номеров

public:
    BaseCourse(std::string_view title, int credits, int maxSeats);
    BaseCourse(const BaseCourse& other);                // глубокая копия
    BaseCourse(BaseCourse&& other) noexcept;
    BaseCourse& operator=(const BaseCourse& other);
    BaseCourse& operator=(BaseCourse&& other) noexcept;
    virtual ~BaseCourse() noexcept;

    [[nodiscard]] static int GetCreatedCount() { return s_createdCount; }

    [[nodiscard]] int GetCode() const { return m_code; }
    [[nodiscard]] const std::string& GetTitle() const { return m_title; }
    [[nodiscard]] int GetCredits() const { return m_credits; }
    [[nodiscard]] int GetMaxSeats() const { return m_maxSeats; }
    [[nodiscard]] int GetEnrolledCount() const { return m_enrolledCount; }
    [[nodiscard]] bool HasFreeSeats(int needed = 1) const { return m_enrolledCount + needed <= m_maxSeats; }
    void EnrollHeads(int count); // занять count мест (для группы больше одного)

    // Передаёт текущий курс преподавателю: внутри вызывается teacher.TakeCourse(*this)
    void AssignTo(Teacher& teacher) const;

    Syllabus& GetSyllabus() { return *m_syllabus; }
    [[nodiscard]] const Syllabus& GetSyllabus() const { return *m_syllabus; }

    // Чисто виртуальные методы: у каждого наследника своя реализация
    [[nodiscard]] virtual std::string Kind() const = 0;
    [[nodiscard]] virtual bool CanBeDropped() const = 0;
    [[nodiscard]] virtual std::unique_ptr<BaseCourse> Clone() const = 0;

    // Виртуальный метод с реализацией по умолчанию
    [[nodiscard]] virtual std::string Describe() const;
};

} // namespace deanery
