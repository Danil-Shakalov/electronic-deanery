#include "elective_course.hpp"
#include "enrollment.hpp"
#include "errors.hpp"
#include "group.hpp"
#include "mandatory_course.hpp"
#include "policies.hpp"
#include "student.hpp"
#include "teacher.hpp"
#include <array>
#include <iostream>
#include <memory>

using namespace deanery;

namespace
{

// Работает только с интерфейсом и не знает, студент это или группа
void PrintEnrollee(const IEnrollable& who)
{
    std::cout << "  заявитель: " << who.EnrolleeName() << ", мест нужно: " << who.HeadCount()
              << ", долг: " << (who.HasDebt() ? "да" : "нет") << "\n";
}

void DemoInterface()
{
    std::cout << "--- Интерфейс IEnrollable и множественное наследование ---\n";
    auto student = std::make_shared<Student>(1, "Иванов Иван Иванович", "ГБ-101");
    auto debtor = std::make_shared<Student>(2, "Петров Пётр Петрович", "ГБ-102", true);
    Group group{ "ПИ-51", std::make_shared<Room>("А-101", 30) };
    group.AddStudent(student);
    group.AddStudent(debtor);
    std::cout << "Student наследует и BasePerson, и IEnrollable. Student и Group реализуют один интерфейс:\n";
    PrintEnrollee(*student);
    PrintEnrollee(*debtor);
    PrintEnrollee(group);
}

void DemoBinding()
{
    std::cout << "--- Раннее и позднее связывание ---\n";
    Student student{ 3, "Сидоров Сергей Сергеевич", "ГБ-103" };
    const BasePerson& person = student; // ссылка на базовый класс
    std::cout << "student.Title()        = " << student.Title() << " (тип выбран при компиляции по типу Student)\n";
    std::cout << "person.Title()         = " << person.Title() << " (невиртуальный: раннее связывание, по типу ссылки)\n";
    std::cout << "person.Role()          = " << person.Role() << " (виртуальный: позднее связывание, по настоящему типу)\n";
}

void DemoDynamicCast()
{
    std::cout << "--- dynamic_cast: записать можно только IEnrollable ---\n";
    std::array<std::unique_ptr<BasePerson>, 2> people{
        std::make_unique<Student>(4, "Орлов Олег Олегович", "ГБ-104"),
        std::make_unique<Teacher>(5, "Кузнецова Анна Петровна"),
    };
    for (const auto& person : people) {
        if (const auto* enrollable = dynamic_cast<const IEnrollable*>(person.get())) {
            std::cout << person->GetName() << ": можно записать на курс (" << enrollable->EnrolleeName() << ")\n";
        } else {
            std::cout << person->GetName() << ": записывать нельзя, IEnrollable не реализован\n";
        }
    }
}

void DemoExceptionsAndPolicy()
{
    std::cout << "--- Исключения и объект поведения (политика допуска) ---\n";
    auto student = std::make_shared<Student>(6, "Смирнов Сергей Сергеевич", "ГБ-106");
    auto debtor = std::make_shared<Student>(7, "Фёдоров Фёдор Фёдорович", "ГБ-107", true);
    auto course = std::make_shared<ElectiveCourse>("Логика", 3, 2);
    std::shared_ptr<BaseCourse> baseCourse = course;

    Enrollment ok{ student, baseCourse, std::make_unique<StrictPolicy>() };
    Enrollment bad{ debtor, baseCourse, std::make_unique<StrictPolicy>() };

    try {
        ok.Process();
        bad.Process();
        std::cout << "Эта строка не выполнится: выше было исключение\n";
    } catch (const DebtError& error) { // от частного типа к общему
        std::cout << "Перехвачено DebtError: " << error.what() << "\n";
    } catch (const EnrollmentError& error) {
        std::cout << "Перехвачено EnrollmentError: " << error.what() << "\n";
    }

    std::cout << "Подменяем политику у той же записи:\n";
    bad.SetPolicy(std::make_unique<LenientPolicy>());
    try {
        bad.Process();
        std::cout << "Статус записи: " << (bad.GetStatus() == EnrollmentStatus::Approved ? "одобрена" : "подана") << "\n";
        Enrollment overflow{ student, baseCourse, std::make_unique<LenientPolicy>() };
        overflow.Process();
    } catch (const NoSeatsError& error) {
        std::cout << "Перехвачено NoSeatsError: " << error.what() << "\n";
    }

    try {
        debtor->TransferToNextCourse();
    } catch (const EnrollmentError& error) {
        std::cout << "Перевод не выполнен: " << error.what() << "\n";
    }

    try {
        MandatoryCourse broken{ "Пустой курс", 0, 10 };
    } catch (const std::logic_error& error) {
        std::cout << "Ошибка программиста (logic_error): " << error.what() << "\n";
    }

    Enrollment late{ student, baseCourse, std::make_unique<StrictPolicy>() };
    course.reset();
    baseCourse.reset();
    try {
        late.Process();
    } catch (const ExpiredObjectError& error) {
        std::cout << "Перехвачено ExpiredObjectError: " << error.what() << "\n";
    }
}

} // namespace

int main()
{
    std::cout << "=== ЛР 5, часть 1: полиморфизм, C++ ===\n\n";
    DemoInterface();
    std::cout << "\n";
    DemoBinding();
    std::cout << "\n";
    DemoDynamicCast();
    std::cout << "\n";
    DemoExceptionsAndPolicy();
    return 0;
}
