#include "concepts.hpp"
#include "course_catalog.hpp"
#include "credits.hpp"
#include "elective_course.hpp"
#include "group.hpp"
#include "mandatory_course.hpp"
#include "printing.hpp"
#include "student.hpp"
#include "teacher.hpp"
#include <iostream>
#include <memory>
#include <string>
#include <vector>

using namespace deanery;

namespace
{

void DemoOverloads()
{
    std::cout << "--- Перегрузка функций ---\n";
    Group group{ "ПИ-51", std::make_shared<Room>("А-101", 30) };
    group.AddStudent(std::make_shared<Student>(1, "Иванов Иван Иванович", "ГБ-101"));
    group.AddStudent(std::make_shared<Student>(2, "Петров Пётр Петрович", "ГБ-102"));

    const auto byId = group.Find(std::uint64_t{ 2 });         // выбрана Find(std::uint64_t)
    const auto bySurname = group.Find(std::string{ "Иванов" }); // выбрана Find(const std::string&)
    std::cout << "Find(2)        -> " << (byId ? byId->GetName() : "не найден") << "\n";
    std::cout << "Find(\"Иванов\") -> " << (bySurname ? bySurname->GetName() : "не найден") << "\n";

    MandatoryCourse algebra{ "Алгебра", 5, 30 };
    Teacher teacher{ 10, "Смирнов Олег Игоревич" };
    teacher.TakeCourse(algebra);        // перегрузка с BaseCourse
    teacher.TakeCourse("Геометрия");    // перегрузка со строкой
    std::cout << teacher << "\n";
}

void DemoOperators()
{
    std::cout << "--- Перегрузка операторов Credits ---\n";
    Credits a{ 5 };
    Credits b{ 3 };
    std::cout << "a = " << a << ", b = " << b << "\n";
    std::cout << "a + b  = " << (a + b) << "\n";
    std::cout << "a * 2  = " << (a * 2) << "\n";
    Credits sum = a;
    sum += b;
    sum *= 2;
    std::cout << "(a += b, *= 2) = " << sum << "\n";
    std::cout << "a == b: " << std::boolalpha << (a == b) << ", a != b: " << (a != b) << "\n";
    std::cout << "a < b: " << (a < b) << ", a > b: " << (a > b) << ", a >= Credits{5}: " << (a >= Credits{ 5 }) << "\n";

    Student student{ 3, "Сидоров Сергей Сергеевич", "ГБ-103" };
    student.AddLoad(Credits{ 6 });
    student.AddLoad(Credits{ 4 });
    std::cout << "Нагрузка студента: " << student.GetLoad() << "\n";
}

void DemoStreamOutput()
{
    std::cout << "--- operator<< для иерархии через ссылку на базовый класс ---\n";
    std::vector<std::unique_ptr<BasePerson>> people;
    people.push_back(std::make_unique<Student>(4, "Орлов Олег Олегович", "ГБ-104"));
    people.push_back(std::make_unique<Teacher>(5, "Кузнецова Анна Петровна"));
    for (const auto& person : people) {
        const BasePerson& reference = *person;
        std::cout << reference << "\n";
    }
    MandatoryCourse course{ "Физика", 4, 40 };
    const BaseCourse& courseRef = course;
    std::cout << courseRef << "\n";
}

void DemoTemplates()
{
    std::cout << "--- Шаблонная функция AverageScore с концептом Numeric ---\n";
    const std::vector<int> intScores{ 5, 4, 4, 3 };
    const std::vector<double> realScores{ 4.5, 3.5 };
    std::cout << "int:    " << AverageScore<int>(intScores) << "\n";
    std::cout << "double: " << AverageScore<double>(realScores) << "\n";
    // AverageScore<std::string>(std::vector<std::string>{}); // не скомпилируется: std::string не удовлетворяет Numeric

    std::cout << "--- Шаблонный класс CourseCatalog<T> ---\n";
    CourseCatalog<MandatoryCourse> mandatory{ "Обязательные" };
    mandatory.Add(std::make_shared<MandatoryCourse>("Алгебра", 5, 30));
    mandatory.Add(std::make_shared<MandatoryCourse>("Программирование", 6, 25));
    CourseCatalog<ElectiveCourse> elective{ "Элективные" };
    elective.Add(std::make_shared<ElectiveCourse>("Шахматы", 2, 10));

    std::cout << mandatory.GetName() << ": " << mandatory.Size() << " курса(ов), всего " << mandatory.TotalCredits() << "\n";
    std::cout << elective.GetName() << ": " << elective.Size() << " курс(ов), всего " << elective.TotalCredits() << "\n";
    const auto big = mandatory.Select([](const MandatoryCourse& course) { return course.GetCredits() >= 6; });
    std::cout << "Шаблонный метод Select (6 з.е. и больше): " << big.size() << " курс «" << big.front()->GetTitle() << "»\n";
}

} // namespace

int main()
{
    std::cout << "=== ЛР 6, часть 1: статический полиморфизм, C++20 ===\n\n";
    DemoOverloads();
    std::cout << "\n";
    DemoOperators();
    std::cout << "\n";
    DemoStreamOutput();
    std::cout << "\n";
    DemoTemplates();
    return 0;
}
