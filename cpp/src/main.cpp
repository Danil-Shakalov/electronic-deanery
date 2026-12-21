#include "course.hpp"
#include "enrollment.hpp"
#include "student.hpp"
#include <iostream>
#include <memory>
#include <utility>

using namespace deanery;

namespace
{

void DemoUniquePtr()
{
    std::cout << "--- unique_ptr: единственный владелец ---\n";
    {
        auto course = std::make_unique<Course>("Алгебра", 3);
        std::cout << "Курс создан, владелец один: " << course->GetTitle() << "\n";
        std::cout << "Конец блока: delete вызывать не нужно\n";
    }
    std::cout << "Блок закончился, курс уже уничтожен\n\n";

    auto first = std::make_unique<Course>("Геометрия", 2);
    std::cout << "Передаём владение через std::move\n";
    auto second = std::move(first);
    std::cout << "first пуст: " << std::boolalpha << (first == nullptr) << "\n";
    std::cout << "second владеет курсом: " << second->GetTitle() << "\n";
    std::cout << "Конец функции, second уничтожит курс\n";
}

void DemoSharedPtr()
{
    std::cout << "--- shared_ptr: несколько владельцев ---\n";
    auto student = std::make_shared<Student>(101, "Иванов И.И.", "ГБ-101");
    std::cout << "Создан студент, use_count = " << student.use_count() << "\n";
    {
        auto copy = student;
        std::cout << "Скопировали указатель, use_count = " << student.use_count() << "\n";
        {
            auto copy2 = copy;
            std::cout << "Ещё одна копия, use_count = " << student.use_count() << "\n";
        }
        std::cout << "Копия 2 уничтожена, use_count = " << student.use_count() << "\n";
    }
    std::cout << "Копия 1 уничтожена, use_count = " << student.use_count() << "\n";
    std::cout << "Последний владелец уходит вместе с концом функции\n";
}

void DemoWeakPtr()
{
    std::cout << "--- weak_ptr: наблюдатель ---\n";
    std::weak_ptr<Student> observer;
    {
        auto student = std::make_shared<Student>(102, "Петров П.П.", "ГБ-102");
        observer = student;
        std::cout << "use_count = " << student.use_count() << " (weak_ptr владельцем не считается)\n";
        if (const auto alive = observer.lock()) {
            std::cout << "lock() вернул указатель, студент жив: " << alive->GetName() << "\n";
        }
        std::cout << "Последний shared_ptr уходит из блока\n";
    }
    if (const auto alive = observer.lock()) {
        std::cout << "Студент ещё жив: " << alive->GetName() << "\n";
    } else {
        std::cout << "lock() вернул пустой указатель: студент уже уничтожен\n";
    }
    std::cout << "expired() = " << std::boolalpha << observer.expired() << "\n";
}

void DemoAggregation()
{
    std::cout << "--- Агрегация: запись наблюдает за студентом и курсом ---\n";
    auto student = std::make_shared<Student>(103, "Сидоров С.С.", "ГБ-103");
    auto course = std::make_shared<Course>("Программирование", 2);
    {
        auto enrollment = std::make_unique<Enrollment>(student, course);
        enrollment->ProcessEnrollment();
        std::cout << "use_count студента = " << student.use_count() << " (запись не владеет)\n";
    }
    std::cout << "Запись уничтожена, студент жив: " << student->GetName() << "\n";

    Enrollment late{ student, course };
    course.reset();
    std::cout << "Курс уничтожен владельцем, запись это видит:\n";
    late.ProcessEnrollment();
}

void DemoRules()
{
    std::cout << "--- Проверка правил и массивы ---\n";
    auto students = std::make_unique<std::shared_ptr<Student>[]>(2);
    students[0] = std::make_shared<Student>(201, "Сидоров С.С.", "ГБ-201", true);
    students[1] = std::make_shared<Student>(202, "Смирнов С.С.", "ГБ-202");
    auto course = std::make_shared<Course>("Базы данных", 1);
    {
        Enrollment debtor{ students[0], course };
        debtor.ProcessEnrollment();
        Enrollment normal{ students[1], course };
        normal.ProcessEnrollment();
        Enrollment overflow{ students[1], course };
        overflow.ProcessEnrollment();
    }
    auto courses = std::make_unique<std::unique_ptr<Course>[]>(2);
    courses[0] = std::make_unique<Course>("История", 10);
    courses[1] = std::make_unique<Course>("Философия", 20);
    std::cout << "Второй курс в массиве: " << courses[1]->GetTitle() << "\n";
    std::cout << "Конец функции: массивы освобождаются сами\n";
}

} // namespace

int main()
{
    std::cout << "=== ЛР 3, часть 2: умные указатели ===\n\n";
    DemoUniquePtr();
    std::cout << "\n";
    DemoSharedPtr();
    std::cout << "\n";
    DemoWeakPtr();
    std::cout << "\n";
    DemoAggregation();
    std::cout << "\n";
    DemoRules();
    return 0;
}
