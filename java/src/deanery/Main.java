package deanery;

import java.util.List;

public class Main {
    /** Работает только с интерфейсом и не знает, студент это или группа. */
    private static void printEnrollee(Enrollable who) {
        System.out.println("  заявитель: " + who.enrolleeName() + ", мест нужно: " + who.headCount()
                + ", долг: " + (who.hasDebt() ? "да" : "нет"));
    }

    public static void main(String[] args) {
        System.out.println("=== ЛР 5, часть 2: полиморфизм, Java ===\n");

        System.out.println("--- Интерфейс Enrollable и множественное наследование ---");
        Student student = new Student(1, "Иванов Иван Иванович", "ГБ-101", false);
        Student debtor = new Student(2, "Петров Пётр Петрович", "ГБ-102", true);
        Group group = new Group("ПИ-51", new Room("А-101", 30));
        group.addStudent(student);
        group.addStudent(debtor);
        printEnrollee(student);
        printEnrollee(debtor);
        printEnrollee(group);

        System.out.println("\n--- Раннее и позднее связывание ---");
        BasePerson person = student; // ссылка на базовый класс
        System.out.println("Student.title()  = " + Student.title());
        System.out.println("BasePerson.title() = " + BasePerson.title() + " (static: выбирается по типу, при компиляции)");
        System.out.println("person.role()    = " + person.role() + " (обычный метод: виртуальный, по настоящему типу)");

        System.out.println("\n--- instanceof: записать можно только Enrollable ---");
        List<BasePerson> people = List.of(student, new Teacher(5, "Кузнецова Анна Петровна"));
        for (BasePerson p : people) {
            if (p instanceof Enrollable enrollable) {
                System.out.println(p.getFullName() + ": можно записать на курс (" + enrollable.enrolleeName() + ")");
            } else {
                System.out.println(p.getFullName() + ": записывать нельзя, Enrollable не реализован");
            }
        }

        System.out.println("\n--- Comparable: порядок курсов по названию ---");
        BaseCourse logic = new ElectiveCourse("Логика", 3, 2);
        BaseCourse algebra = new MandatoryCourse("Алгебра", 5, 30);
        System.out.println("Алгебра.compareTo(Логика) = " + algebra.compareTo(logic) + " (отрицательное: Алгебра раньше)");

        System.out.println("\n--- Исключения, finally и объект поведения ---");
        Enrollment ok = new Enrollment(student, logic, new StrictPolicy());
        Enrollment bad = new Enrollment(debtor, logic, new StrictPolicy());
        try {
            ok.process();
            bad.process();
            System.out.println("Эта строка не выполнится: выше было исключение");
        } catch (DebtException e) { // от частного типа к общему
            System.out.println("Перехвачено DebtException: " + e.getMessage());
        } catch (EnrollmentException e) {
            System.out.println("Перехвачено EnrollmentException: " + e.getMessage());
        } finally {
            System.out.println("finally: выполняется и после успеха, и после исключения.");
        }

        System.out.println("Подменяем политику у той же записи:");
        bad.setPolicy(new LenientPolicy());
        try {
            bad.process();
            System.out.println("Статус записи: " + bad.getStatus());
            new Enrollment(student, logic, new LenientPolicy()).process();
        } catch (NoSeatsException e) {
            System.out.println("Перехвачено NoSeatsException: " + e.getMessage());
        } catch (EnrollmentException e) {
            System.out.println("Перехвачено EnrollmentException: " + e.getMessage());
        } finally {
            System.out.println("finally: выполняется и после успеха, и после исключения.");
        }

        try {
            debtor.transferToNextCourse();
        } catch (DebtException e) {
            System.out.println("Перевод не выполнен: " + e.getMessage());
        }

        try {
            new MandatoryCourse("Пустой курс", 0, 10);
        } catch (IllegalArgumentException e) {
            System.out.println("Ошибка программиста (IllegalArgumentException): " + e.getMessage());
        }
    }
}
