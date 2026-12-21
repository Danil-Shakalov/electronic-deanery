package deanery;

import java.util.ArrayList;
import java.util.Collection;
import java.util.Comparator;
import java.util.List;
import java.util.Map;
import java.util.concurrent.atomic.AtomicInteger;
import java.util.function.Predicate;
import java.util.stream.Collectors;

public class Main {
    /** Обобщённой лямбды нет, поэтому вместо неё обобщённый метод. */
    private static <T> void printAll(String label, Collection<T> items) {
        StringBuilder text = new StringBuilder(label + ":");
        for (T item : items) {
            text.append(" [").append(item).append("]");
        }
        System.out.println(text);
    }

    private static BaseCourse mandatory(String title, int credits, int seats, int enrolled) throws NoSeatsException {
        BaseCourse course = new MandatoryCourse(title, credits, seats);
        course.enrollHeads(enrolled);
        return course;
    }

    private static BaseCourse elective(String title, int credits, int seats, int enrolled) throws NoSeatsException {
        BaseCourse course = new ElectiveCourse(title, credits, seats);
        course.enrollHeads(enrolled);
        return course;
    }

    public static void main(String[] args) throws NoSeatsException {
        System.out.println("=== ЛР 7, часть 2: коллекции, Stream API, лямбды, Java ===\n");
        Deanery office = new Deanery();

        System.out.println("--- Коллекции ---");
        office.courses().add(mandatory("Алгебра", 5, 30, 28));
        office.courses().add(elective("Шахматы", 2, 10, 3));
        office.courses().add(mandatory("Программирование", 6, 25, 25));
        office.courses().add(elective("Логика", 3, 15, 9));
        office.courses().add(elective("Теория игр", 4, 12, 4));
        String[] yearNames = {"1 курс", "2 курс", "3 курс"}; // массив T[] вместо std::array
        System.out.println("Массив: " + yearNames.length + " учебных года, первый — " + yearNames[0]);
        office.waitlist().addAll(List.of("Орлов", "Петров", "Сидоров", "Иванов"));
        printAll("LinkedList очередь ожидания", office.waitlist());
        office.results().put("Иванов", new ExamResult.Score(5));
        office.results().put("Петров", new ExamResult.PassFail(false));
        office.results().put("Сидоров", new ExamResult.Absent());
        System.out.println("TreeMap по ключу: у Петров — " + ExamResult.describe(office.results().get("Петров")));
        List<BaseCourse> firstThree = office.courses().subList(0, 3); // окно без копирования, аналог span
        System.out.println("subList, первые 3 курса: " + firstThree.stream().map(BaseCourse::getTitle).toList());

        System.out.println("\n--- Алгоритмы (Collections и Stream API) ---");
        List<BaseCourse> courses = office.courses();
        Comparator<BaseCourse> byCredits = Comparator.comparingInt(BaseCourse::getCredits);
        BaseCourse smallest = courses.stream().min(byCredits).orElseThrow();
        BaseCourse largest = courses.stream().max(byCredits).orElseThrow();
        System.out.println("min: " + smallest.getTitle() + " (" + smallest.getCredits() + " з.е.)");
        System.out.println("max: " + largest.getTitle() + " (" + largest.getCredits() + " з.е.)");
        boolean found = courses.stream().filter(c -> c.getTitle().equals("Логика")).findFirst().isPresent();
        System.out.println("filter + findFirst: курс «Логика» " + (found ? "найден" : "не найден"));
        System.out.println("contains: «Сидоров» в очереди " + (office.waitlist().contains("Сидоров") ? "есть" : "нет"));
        List<String> copied = new ArrayList<>(office.waitlist());
        List<String> withO = office.waitlist().stream().filter(name -> name.contains("ид")).toList();
        System.out.println("копия: " + copied.size() + " имён; filter (содержат «ид»): " + withO.size());
        List<Integer> creditsList = courses.stream().map(BaseCourse::getCredits).toList();
        printAll("map: зачётные единицы", creditsList);
        courses.sort(byCredits.reversed());
        System.out.println("sort по убыванию з.е.: " + courses.stream().map(BaseCourse::getTitle).toList());
        boolean anyFull = courses.stream().anyMatch(c -> !c.hasFreeSeats(1));
        System.out.println("anyMatch: есть курс без свободных мест — " + anyFull);
        System.out.println("filter + map (элективные курсы): "
                + courses.stream().filter(BaseCourse::canBeDropped).map(BaseCourse::getTitle).collect(Collectors.toList()));
        office.waitlist().remove("Орлов");
        printAll("remove: очередь после удаления", office.waitlist());
        courses.removeIf(c -> c.canBeDropped() && c.getEnrolledCount() < 5);
        System.out.println("removeIf: после отмены малонаборных курсов осталось " + courses.size());
        int before = office.waitlist().size();
        office.waitlist().removeIf(name -> {
            ExamResult result = office.results().get(name);
            return result != null && ExamResult.isDebt(result);
        });
        System.out.println("removeIf: из очереди убрано должников — " + (before - office.waitlist().size()));

        System.out.println("\n--- sealed interface + record (аналог variant) ---");
        for (Map.Entry<String, ExamResult> entry : office.results().entrySet()) {
            System.out.println(entry.getKey() + ": " + ExamResult.describe(entry.getValue()) + ", долг: "
                    + (ExamResult.isDebt(entry.getValue()) ? "да" : "нет"));
        }

        System.out.println("\n--- Лямбды и захват ---");
        int threshold = 3;
        Predicate<BaseCourse> byValue = course -> course.getCredits() >= threshold;
        // threshold = 6; // ошибка компиляции: local variables referenced from a lambda expression must be final
        System.out.println("Java захватывает только «эффективно финальные» переменные: порог изменить нельзя.");
        System.out.println("захват значения (порог 3): " + courses.stream().filter(byValue).count() + " курса(ов)");
        AtomicInteger changingThreshold = new AtomicInteger(3); // объект-обёртка можно менять и после создания лямбды
        Predicate<BaseCourse> byReference = course -> course.getCredits() >= changingThreshold.get();
        changingThreshold.set(6);
        System.out.println("через AtomicInteger (порог 6): " + courses.stream().filter(byReference).count() + " курса(ов)");

        System.out.println("--- Predicate в поле и this ---");
        System.out.println("правило по умолчанию, видно курсов: " + office.countVisible());
        office.setVisibleRule(course -> course.getCredits() >= 5);
        System.out.println("правило «5 з.е. и больше»,    видно: " + office.countVisible());
        office.setVisibleRule(BaseCourse::canBeDropped);
        System.out.println("правило «только элективные»,  видно: " + office.countVisible());
        System.out.println("this накопил проверок: " + office.getCheckedCount());

        System.out.println("\n--- List<BasePerson> (массив из ЛР 4) ---");
        List<BasePerson> people = new ArrayList<>();
        people.add(new Student(1, "Иванов Иван Иванович", "ГБ-101", false));
        people.add(new Teacher(2, "Кузнецова Анна Петровна"));
        people.add(new Student(3, "Антонов Антон Антонович", "ГБ-103", false));
        people.sort(Comparator.comparing(BasePerson::getFullName));
        people.forEach(person -> System.out.println(person.describe()));
    }
}
