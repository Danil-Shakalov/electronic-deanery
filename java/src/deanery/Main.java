package deanery;


public class Main {
    public static void main(String[] args) {
        System.out.println("=== ЛР 4, часть 2: наследование, Java ===\n");

        System.out.println("--- Массив BasePerson разных наследников ---");
        BasePerson[] people = {
            new Student(1, "Иванов Иван Иванович", "ГБ-101", false),
            new Teacher(2, "Кузнецова Анна Петровна"),
            new Student(3, "Петров Пётр Петрович", "ГБ-102", true),
        };
        System.out.println();
        for (BasePerson person : people) {
            System.out.println(person.role() + ": " + person.describe());
        }

        System.out.println("\n--- Переопределение, this, статические члены ---");
        MandatoryCourse algebra = new MandatoryCourse("Алгебра", 5, 30);
        ElectiveCourse chess = new ElectiveCourse("Шахматы", 2, 10);
        System.out.println("С вызовом super.describe(): " + algebra.describe());
        System.out.println("Без вызова super.describe(): " + chess.describe());
        Teacher teacher = new Teacher(10, "Смирнов Олег Игоревич");
        algebra.assignTo(teacher);
        chess.assignTo(teacher);
        System.out.println(teacher.describe());
        System.out.println("Статический счётчик: создано курсов = " + BaseCourse.getCreatedCount());

        System.out.println("\n--- Глубокая копия: конструктор копирования и copy() ---");
        MandatoryCourse original = new MandatoryCourse("Программирование", 6, 25);
        original.getSyllabus().addTopic("Переменные");
        original.getSyllabus().addTopic("Циклы");
        MandatoryCourse copy = new MandatoryCourse(original);
        copy.getSyllabus().setTopic(0, "ИЗМЕНЕНО В КОПИИ");
        System.out.println("Тема 0 у оригинала: " + original.getSyllabus().getTopic(0));
        System.out.println("Тема 0 у копии:     " + copy.getSyllabus().getTopic(0));
        BaseCourse clone = original.copy();
        clone.getSyllabus().setTopic(1, "ИЗМЕНЕНО В КЛОНЕ");
        System.out.println("Тема 1 у оригинала: " + original.getSyllabus().getTopic(1));
        System.out.println("Тема 1 у клона:     " + clone.getSyllabus().getTopic(1));

        System.out.println("\n--- Поверхностная копия: Group делит Room ---");
        Room room = new Room("А-101", 30);
        Group first = new Group("ПИ-51", room);
        Group second = new Group(first);
        second.rename("ПИ-52");
        second.getRoom().setCapacity(15);
        System.out.println(first.describe());
        System.out.println(second.describe());

        System.out.println("\n--- Сравнение по содержимому: equals и hashCode ---");
        Student a = new Student(7, "Орлов Олег Олегович", "ГБ-107", false);
        Student b = new Student(a);
        System.out.println("a == b: " + (a == b) + ", a.equals(b): " + a.equals(b)
                + ", хеши равны: " + (a.hashCode() == b.hashCode()));
        System.out.println("Курсы «Алгебра» равны: " + algebra.equals(new MandatoryCourse("Алгебра", 1, 1)));
        System.out.println("Курсы разных видов равны: " + algebra.equals(new ElectiveCourse("Алгебра", 1, 1)));

        System.out.println("\n--- Запись на курс ---");
        Student student = new Student(6, "Смирнов Сергей Сергеевич", "ГБ-106", false);
        BaseCourse logic = new ElectiveCourse("Логика", 3, 1);
        new Enrollment(student, logic).processEnrollment();
        new Enrollment(student, logic).processEnrollment();
        System.out.println("Краткое имя: " + student.shortName());
    }
}
