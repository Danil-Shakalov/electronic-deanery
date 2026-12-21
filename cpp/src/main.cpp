#include "deanery.hpp"
#include "elective_course.hpp"
#include "mandatory_course.hpp"
#include "printing.hpp"
#include "student.hpp"
#include "teacher.hpp"
#include <algorithm>
#include <array>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

using namespace deanery;

namespace
{

// Обобщённая лямбда: работает с любым контейнером, элементы которого можно вывести в поток
const auto printAll = [](const std::string& label, const auto& container) {
    std::cout << label << ":";
    for (const auto& item : container) {
        std::cout << " [" << item << "]";
    }
    std::cout << "\n";
};

std::unique_ptr<BaseCourse> MakeMandatory(const char* title, int credits, int seats, int enrolled)
{
    auto course = std::make_unique<MandatoryCourse>(title, credits, seats);
    course->EnrollHeads(enrolled);
    return course;
}

std::unique_ptr<BaseCourse> MakeElective(const char* title, int credits, int seats, int enrolled)
{
    auto course = std::make_unique<ElectiveCourse>(title, credits, seats);
    course->EnrollHeads(enrolled);
    return course;
}

void DemoContainers(Deanery& office)
{
    std::cout << "--- Контейнеры ---\n";
    // std::vector<unique_ptr<BaseCourse>>: объекты базового и производных классов в одном контейнере
    office.AddCourse(MakeMandatory("Алгебра", 5, 30, 28));
    office.AddCourse(MakeElective("Шахматы", 2, 10, 3));
    office.AddCourse(MakeMandatory("Программирование", 6, 25, 25));
    office.AddCourse(MakeElective("Логика", 3, 15, 9));
    office.AddCourse(MakeElective("Теория игр", 4, 12, 4));

    const std::array<std::string_view, 3> yearNames{ "1 курс", "2 курс", "3 курс" }; // std::array: размер известен заранее
    std::cout << "std::array: " << yearNames.size() << " учебных года, первый — " << yearNames.front() << "\n";

    for (const auto& name : { "Орлов", "Петров", "Сидоров", "Иванов" }) {
        office.AddToWaitlist(name);
    }
    printAll("std::list очередь ожидания", office.Waitlist());

    office.SetResult("Иванов", Score{ 5 });
    office.SetResult("Петров", PassFail{ false });
    office.SetResult("Сидоров", Absent{});
    std::cout << "std::map по ключу: у Петров — " << DescribeResult(office.Results().at("Петров")) << "\n";

    // std::span: окно на первые три курса без копирования
    const std::span<const std::unique_ptr<BaseCourse>> firstThree{ office.Courses().data(), 3 };
    std::cout << "std::span, первые 3 курса:";
    std::ranges::for_each(firstThree, [](const auto& course) { std::cout << " " << course->GetTitle(); });
    std::cout << "\n";
}

void DemoAlgorithms(Deanery& office)
{
    std::cout << "--- Алгоритмы ---\n";
    auto& courses = office.Courses();
    const auto byCredits = [](const auto& left, const auto& right) { return left->GetCredits() < right->GetCredits(); };

    const auto smallest = std::min_element(courses.begin(), courses.end(), byCredits);
    const auto largest = std::max_element(courses.begin(), courses.end(), byCredits);
    std::cout << "min_element: " << (*smallest)->GetTitle() << " (" << (*smallest)->GetCredits() << " з.е.)\n";
    std::cout << "max_element: " << (*largest)->GetTitle() << " (" << (*largest)->GetCredits() << " з.е.)\n";

    const auto found = std::find_if(courses.begin(), courses.end(),
                                    [](const auto& course) { return course->GetTitle() == "Логика"; });
    std::cout << "find_if: курс «Логика» " << (found != courses.end() ? "найден" : "не найден") << "\n";
    const auto& waitlist = office.Waitlist();
    std::cout << "find: «Сидоров» в очереди " << (std::find(waitlist.begin(), waitlist.end(), "Сидоров") != waitlist.end() ? "есть" : "нет") << "\n";

    std::vector<std::string> copied;
    std::copy(waitlist.begin(), waitlist.end(), std::back_inserter(copied));
    std::vector<std::string> withO;
    std::copy_if(waitlist.begin(), waitlist.end(), std::back_inserter(withO),
                 [](const std::string& name) { return name.find("ид") != std::string::npos; });
    std::cout << "copy: скопировано " << copied.size() << " имён; copy_if (содержат «ид»): " << withO.size() << "\n";

    std::vector<int> creditsList(courses.size());
    std::transform(courses.begin(), courses.end(), creditsList.begin(),
                   [](const auto& course) { return course->GetCredits(); });
    printAll("transform: зачётные единицы", creditsList);

    std::ranges::sort(courses, [](const auto& left, const auto& right) {
        return left->GetCredits() > right->GetCredits(); // по убыванию з.е.
    });
    std::cout << "sort по убыванию з.е.:";
    std::ranges::for_each(courses, [](const auto& course) { std::cout << " " << course->GetTitle(); });
    std::cout << "\n";

    const bool anyFull = std::any_of(courses.begin(), courses.end(), [](const auto& course) { return !course->HasFreeSeats(); });
    std::cout << "any_of: есть курс без свободных мест — " << std::boolalpha << anyFull << "\n";

    std::cout << "views::filter + views::transform (элективные курсы):";
    auto electiveTitles = courses
        | std::views::filter([](const auto& course) { return course->CanBeDropped(); })
        | std::views::transform([](const auto& course) { return course->GetTitle(); });
    for (const auto& title : electiveTitles) {
        std::cout << " " << title;
    }
    std::cout << "\n";

    // remove + erase: убрать из очереди «Орлов»
    const auto newEnd = std::remove(office.Waitlist().begin(), office.Waitlist().end(), std::string{ "Орлов" });
    office.Waitlist().erase(newEnd, office.Waitlist().end());
    printAll("remove + erase: очередь после удаления", office.Waitlist());

    // remove_if + erase: отмена элективных курсов, где записано меньше 5 человек
    const auto cancelledEnd = std::remove_if(courses.begin(), courses.end(), [](const auto& course) {
        return course->CanBeDropped() && course->GetEnrolledCount() < 5;
    });
    courses.erase(cancelledEnd, courses.end());
    std::cout << "remove_if + erase: после отмены малонаборных курсов осталось " << courses.size() << "\n";
    // std::erase_if (C++20): убрать из очереди тех, у кого есть долг по результатам
    const auto erased = std::erase_if(office.Waitlist(), [&office](const std::string& name) {
        const auto result = office.Results().find(name);
        return result != office.Results().end() && IsDebt(result->second);
    });
    std::cout << "erase_if: из очереди убрано должников — " << erased << "\n";
}

void DemoVariant(const Deanery& office)
{
    std::cout << "--- std::variant и std::visit ---\n";
    for (const auto& [name, result] : office.Results()) {
        std::cout << name << ": " << DescribeResult(result) << ", долг: " << (IsDebt(result) ? "да" : "нет") << "\n";
    }
    // Обобщённая лямбда в visit: одна лямбда принимает значения разных типов
    const auto kindName = [](const auto& value) {
        using T = std::decay_t<decltype(value)>;
        if constexpr (std::is_same_v<T, Score>) {
            return std::string{ "баллы" };
        } else if constexpr (std::is_same_v<T, PassFail>) {
            return std::string{ "зачёт/незачёт" };
        } else {
            return std::string{ "неявка" };
        }
    };
    std::cout << "visit с обобщённой лямбдой: " << std::visit(kindName, ExamResult{ Score{ 4 } }) << ", "
              << std::visit(kindName, ExamResult{ PassFail{ true } }) << ", " << std::visit(kindName, ExamResult{ Absent{} })
              << "\n";
}

void DemoLambdas(Deanery& office)
{
    std::cout << "--- Лямбда-функции и захват ---\n";
    int threshold = 3;
    const auto byValue = [threshold](const BaseCourse& course) { return course.GetCredits() >= threshold; };
    const auto byReference = [&threshold](const BaseCourse& course) { return course.GetCredits() >= threshold; };
    threshold = 6; // меняем после создания лямбд
    const auto& courses = office.Courses();
    const auto countWith = [&courses](const auto& rule) {
        return std::count_if(courses.begin(), courses.end(), [&rule](const auto& course) { return rule(*course); });
    };
    std::cout << "порог изменён на 6 после создания лямбд\n";
    std::cout << "захват по значению (порог 3 остался):   " << countWith(byValue) << " курса(ов)\n";
    std::cout << "захват по ссылке (видит новый порог 6): " << countWith(byReference) << " курса(ов)\n";

    std::cout << "--- std::function в поле и [this] ---\n";
    std::cout << "правило по умолчанию, видно курсов: " << office.CountVisible() << "\n";
    office.SetVisibleRule([](const BaseCourse& course) { return course.GetCredits() >= 5; });
    std::cout << "правило «5 з.е. и больше»,    видно: " << office.CountVisible() << "\n";
    office.SetVisibleRule([](const BaseCourse& course) { return course.CanBeDropped(); });
    std::cout << "правило «только элективные»,  видно: " << office.CountVisible() << "\n";
    std::cout << "[this] накопил проверок: " << office.GetCheckedCount() << "\n";
}

void DemoPeople()
{
    std::cout << "--- vector<unique_ptr<BasePerson>> (массив из ЛР 4) ---\n";
    std::vector<std::unique_ptr<BasePerson>> people;
    people.push_back(std::make_unique<Student>(1, "Иванов Иван Иванович", "ГБ-101"));
    people.push_back(std::make_unique<Teacher>(2, "Кузнецова Анна Петровна"));
    people.push_back(std::make_unique<Student>(3, "Антонов Антон Антонович", "ГБ-103"));
    std::ranges::sort(people, [](const auto& left, const auto& right) { return left->GetName() < right->GetName(); });
    std::ranges::for_each(people, [](const auto& person) { std::cout << *person << "\n"; });
}

} // namespace

int main()
{
    std::cout << "=== ЛР 7, часть 1: контейнеры, алгоритмы, лямбды, C++20 ===\n\n";
    Deanery office;
    DemoContainers(office);
    std::cout << "\n";
    DemoAlgorithms(office);
    std::cout << "\n";
    DemoVariant(office);
    std::cout << "\n";
    DemoLambdas(office);
    std::cout << "\n";
    DemoPeople();
    return 0;
}
