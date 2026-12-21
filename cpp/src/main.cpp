#include "elective_course.hpp"
#include "enrollment.hpp"
#include "group.hpp"
#include "mandatory_course.hpp"
#include "student.hpp"
#include "teacher.hpp"
#include <array>
#include <iostream>
#include <memory>

using namespace deanery;

namespace
{

void DemoPolymorphicArray()
{
    std::cout << "--- Массив std::unique_ptr<BasePerson> разных наследников ---\n";
    std::array<std::unique_ptr<BasePerson>, 3> people{
        std::make_unique<Student>(1, "Иванов Иван Иванович", "ГБ-101"),
        std::make_unique<Teacher>(2, "Кузнецова Анна Петровна"),
        std::make_unique<Student>(3, "Петров Пётр Петрович", "ГБ-102", true),
    };
    std::cout << "\nРабота через указатель на базовый класс:\n";
    for (const auto& person : people) {
        std::cout << person->Role() << ": " << person->Describe() << "\n";
    }
    std::cout << "\nКонец блока: массив уничтожает объекты через указатель на BasePerson.\n";
    std::cout << "Деструкторы идут в обратном порядке: сначала наследник, потом база.\n";
}

void DemoOverrideAndThis()
{
    std::cout << "--- Переопределение и this ---\n";
    MandatoryCourse algebra{ "Алгебра", 5, 30 };
    ElectiveCourse chess{ "Шахматы", 2, 10 };
    std::cout << "С вызовом базового метода: " << algebra.Describe() << "\n";
    std::cout << "Без вызова базового метода: " << chess.Describe() << "\n";

    Teacher teacher{ 10, "Смирнов Олег Игоревич" };
    algebra.AssignTo(teacher); // курс передаёт себя преподавателю через this
    chess.AssignTo(teacher);
    std::cout << teacher.Describe() << "\n";

    std::cout << "\nСтатический счётчик: создано курсов = " << BaseCourse::GetCreatedCount() << "\n";
}

void DemoCopying()
{
    std::cout << "--- Глубокая копия: конструктор копирования и Clone() ---\n";
    MandatoryCourse original{ "Программирование", 6, 25 };
    original.GetSyllabus().AddTopic("Переменные");
    original.GetSyllabus().AddTopic("Циклы");

    MandatoryCourse copy{ original }; // конструктор копирования
    copy.GetSyllabus().SetTopic(0, "ИЗМЕНЕНО В КОПИИ");
    std::cout << "Тема 0 у оригинала: " << original.GetSyllabus().GetTopic(0) << "\n";
    std::cout << "Тема 0 у копии:     " << copy.GetSyllabus().GetTopic(0) << "\n";

    std::cout << "\nClone() через указатель на базовый класс:\n";
    const BaseCourse& baseRef = original;
    std::unique_ptr<BaseCourse> clone = baseRef.Clone();
    clone->GetSyllabus().SetTopic(1, "ИЗМЕНЕНО В КЛОНЕ");
    std::cout << "Тема 1 у оригинала: " << original.GetSyllabus().GetTopic(1) << "\n";
    std::cout << "Тема 1 у клона:     " << clone->GetSyllabus().GetTopic(1) << "\n";
    std::cout << "Клон имеет тип: " << clone->Kind() << "\n";

    std::cout << "\nПрисваивание (с проверкой самоприсваивания):\n";
    copy = original;
    copy = copy;
    std::cout << "\nКонец блока:\n";
}

void DemoShallowCopy()
{
    std::cout << "--- Поверхностная копия: Group делит Room через shared_ptr ---\n";
    auto room = std::make_shared<Room>("А-101", 30);
    Group first{ "ПИ-51", room };
    Group second = first; // копия делит аудиторию с оригиналом
    second.Rename("ПИ-52");
    second.GetRoom()->SetCapacity(15); // меняем аудиторию через копию
    std::cout << first.Describe() << "\n";
    std::cout << second.Describe() << "\n";
    std::cout << "Аудитория одна на двоих, use_count = " << room.use_count() << "\n";
}

void DemoStrings()
{
    std::cout << "--- Строки std::string ---\n";
    Student student{ 5, "Сидоров Сергей Сергеевич", "ГБ-105" };
    const std::string group = "ПИ-51";
    const std::string label = group + ": " + student.ShortName(); // конкатенация
    std::cout << label << "\n";
    const auto dash = group.find('-');
    std::cout << "Позиция дефиса: " << dash << ", факультет: " << group.substr(0, dash)
              << ", номер: " << group.substr(dash + 1) << "\n";
    std::cout << "Сравнение групп ПИ-51 и ПИ-52: " << (group.compare("ПИ-52") < 0 ? "ПИ-51 раньше" : "ПИ-52 раньше")
              << "\n";
}

void DemoEnrollment()
{
    std::cout << "--- Запись на курс (агрегация) ---\n";
    auto student = std::make_shared<Student>(6, "Смирнов Сергей Сергеевич", "ГБ-106");
    std::shared_ptr<BaseCourse> course = std::make_shared<ElectiveCourse>("Логика", 3, 1);
    Enrollment first{ student, course };
    first.ProcessEnrollment();
    Enrollment second{ student, course };
    second.ProcessEnrollment();
}

} // namespace

int main()
{
    std::cout << "=== ЛР 4, часть 1: наследование, C++ ===\n\n";
    DemoPolymorphicArray();
    std::cout << "\n";
    DemoOverrideAndThis();
    std::cout << "\n";
    DemoCopying();
    std::cout << "\n";
    DemoShallowCopy();
    std::cout << "\n";
    DemoStrings();
    std::cout << "\n";
    DemoEnrollment();
    return 0;
}
