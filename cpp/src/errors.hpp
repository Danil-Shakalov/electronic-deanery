#pragma once

#include <stdexcept>
#include <string>

namespace deanery
{

// Общий предок ошибок деканата: нарушение правила предметной области
class EnrollmentError : public std::runtime_error
{
public:
    explicit EnrollmentError(const std::string& message)
        : std::runtime_error{ message }
    {
    }
};

class DebtError : public EnrollmentError
{
public:
    explicit DebtError(const std::string& who)
        : EnrollmentError{ "У " + who + " есть задолженность" }
    {
    }
};

class NoSeatsError : public EnrollmentError
{
public:
    explicit NoSeatsError(const std::string& courseTitle)
        : EnrollmentError{ "На курс «" + courseTitle + "» нет свободных мест" }
    {
    }
};

class ExpiredObjectError : public EnrollmentError
{
public:
    explicit ExpiredObjectError(const std::string& what)
        : EnrollmentError{ what + " уже не существует" }
    {
    }
};

// Логическая ошибка программиста: неверные аргументы
class InvalidCourseError : public std::logic_error
{
public:
    explicit InvalidCourseError(const std::string& message)
        : std::logic_error{ message }
    {
    }
};

} // namespace deanery
