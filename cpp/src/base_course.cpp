#include "base_course.hpp"
#include "errors.hpp"
#include "teacher.hpp"
#include <iostream>
#include <utility>

namespace deanery
{

BaseCourse::BaseCourse(std::string_view title, int credits, int maxSeats)
    : m_code{ NextCode() }
    , m_maxSeats{ maxSeats }
    , m_syllabus{ std::make_unique<Syllabus>() }
    , m_title{ title }
    , m_credits{ credits }
{
    if (credits <= 0 || maxSeats < 0) {
        throw InvalidCourseError{ "Курс «" + m_title + "»: неверные зачётные единицы или число мест" };
    }
    std::cout << "[Конструктор] BaseCourse #" << m_code << " «" << m_title << "»\n";
}

BaseCourse::BaseCourse(const BaseCourse& other)
    : m_code{ NextCode() }
    , m_maxSeats{ other.m_maxSeats }
    , m_enrolledCount{ other.m_enrolledCount }
    , m_syllabus{ std::make_unique<Syllabus>(*other.m_syllabus) } // глубокая копия: свой экземпляр
    , m_title{ other.m_title }
    , m_credits{ other.m_credits }
{
    std::cout << "[Копирование] BaseCourse #" << other.m_code << " -> #" << m_code << "\n";
}

BaseCourse::BaseCourse(BaseCourse&& other) noexcept
    : m_code{ other.m_code }
    , m_maxSeats{ other.m_maxSeats }
    , m_enrolledCount{ other.m_enrolledCount }
    , m_syllabus{ std::move(other.m_syllabus) }
    , m_title{ std::move(other.m_title) }
    , m_credits{ other.m_credits }
{
    std::cout << "[Перемещение] BaseCourse #" << m_code << "\n";
}

BaseCourse& BaseCourse::operator=(const BaseCourse& other)
{
    if (this == &other) { // проверка самоприсваивания
        return *this;
    }
    m_maxSeats = other.m_maxSeats;
    m_enrolledCount = other.m_enrolledCount;
    m_syllabus = std::make_unique<Syllabus>(*other.m_syllabus);
    m_title = other.m_title;
    m_credits = other.m_credits;
    std::cout << "[Присваивание] BaseCourse #" << other.m_code << " -> #" << m_code << "\n";
    return *this; // возвращаем *this, чтобы работали цепочки a = b = c
}

BaseCourse& BaseCourse::operator=(BaseCourse&& other) noexcept
{
    if (this != &other) {
        m_maxSeats = other.m_maxSeats;
        m_enrolledCount = other.m_enrolledCount;
        m_syllabus = std::move(other.m_syllabus);
        m_title = std::move(other.m_title);
        m_credits = other.m_credits;
    }
    return *this;
}

BaseCourse::~BaseCourse() noexcept
{
    std::cout << "[Деструктор] BaseCourse #" << m_code << " «" << m_title << "»\n";
}

void BaseCourse::EnrollHeads(int count)
{
    if (!HasFreeSeats(count)) {
        throw NoSeatsError{ m_title };
    }
    m_enrolledCount += count;
}

void BaseCourse::AssignTo(Teacher& teacher) const
{
    teacher.TakeCourse(*this); // this: передаём текущий объект другому объекту
}

std::string BaseCourse::Describe() const
{
    return "Курс #" + std::to_string(m_code) + " «" + m_title + "», " + std::to_string(m_credits)
        + " з.е., занято " + std::to_string(m_enrolledCount) + "/" + std::to_string(m_maxSeats);
}

} // namespace deanery
