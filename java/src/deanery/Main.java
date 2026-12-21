package deanery;

import java.util.List;

public class Main {
    public static void main(String[] args) {
        System.out.println("=== ЛР 6, часть 2: статический полиморфизм, Java ===\n");

        System.out.println("--- Перегрузка методов ---");
        Group group = new Group("ПИ-51", new Room("А-101", 30));
        group.addStudent(new Student(1, "Иванов Иван Иванович", "ГБ-101", false));
        group.addStudent(new Student(2, "Петров Пётр Петрович", "ГБ-102", false));
        Student byId = group.find(2L);
        Student bySurname = group.find("Иванов");
        System.out.println("find(2L)        -> " + (byId != null ? byId.getFullName() : "не найден"));
        System.out.println("find(\"Иванов\") -> " + (bySurname != null ? bySurname.getFullName() : "не найден"));
        MandatoryCourse algebra = new MandatoryCourse("Алгебра", 5, 30);
        Teacher teacher = new Teacher(10, "Смирнов Олег Игоревич");
        teacher.takeCourse(algebra);
        teacher.takeCourse("Геометрия");
        System.out.println(teacher.describe());

        System.out.println("\n--- Credits: вместо перегрузки операторов методы plus и times ---");
        Credits a = new Credits(5);
        Credits b = new Credits(3);
        System.out.println("a = " + a + ", b = " + b);
        System.out.println("a.plus(b)   = " + a.plus(b));
        System.out.println("a.times(2)  = " + a.times(2));
        System.out.println("a.equals(b) = " + a.equals(b) + ", a.compareTo(b) = " + a.compareTo(b));
        System.out.println("a == new Credits(5): " + (a == new Credits(5)) + " (== сравнивает ссылки), equals: "
                + a.equals(new Credits(5)));
        Student student = new Student(3, "Сидоров Сергей Сергеевич", "ГБ-103", false);
        student.addLoad(new Credits(6));
        student.addLoad(new Credits(4));
        System.out.println("Нагрузка студента: " + student.getLoad());
        System.out.println("Доступ в пределах пакета (аналог friend): " + CreditsReport.format(student.getLoad()));

        System.out.println("\n--- Обобщённый метод Statistics.averageScore<T extends Number> ---");
        System.out.println("Integer: " + Statistics.averageScore(List.of(5, 4, 4, 3)));
        System.out.println("Double:  " + Statistics.averageScore(List.of(4.5, 3.5)));
        // Statistics.averageScore(List.of("a")); // ошибка компиляции: String не наследует Number

        System.out.println("\n--- Обобщённый класс CourseCatalog<T extends BaseCourse> ---");
        CourseCatalog<MandatoryCourse> mandatory = new CourseCatalog<>("Обязательные");
        mandatory.add(new MandatoryCourse("Алгебра", 5, 30));
        mandatory.add(new MandatoryCourse("Программирование", 6, 25));
        CourseCatalog<ElectiveCourse> elective = new CourseCatalog<>("Элективные");
        elective.add(new ElectiveCourse("Шахматы", 2, 10));
        System.out.println(mandatory.getName() + ": " + mandatory.size() + " курса(ов), всего " + mandatory.totalCredits());
        System.out.println(elective.getName() + ": " + elective.size() + " курс(ов), всего " + elective.totalCredits());
        System.out.println("Обобщённый метод map (названия): " + mandatory.map(BaseCourse::getTitle));
        System.out.println("select (6 з.е. и больше): " + mandatory.select(c -> c.getCredits() >= 6).size());
    }
}
