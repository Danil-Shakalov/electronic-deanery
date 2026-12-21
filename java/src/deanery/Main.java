package deanery;

public class Main {
    /** Курс живёт только внутри метода: после возврата на него не остаётся ссылок. */
    private static void createTemporaryCourse() {
        Course temp = new Course("Временный курс", 5);
        System.out.println("Создан " + temp);
    }

    public static void main(String[] args) throws InterruptedException {
        System.out.println("=== ЛР 3, часть 1: Java ===\n");

        System.out.println("--- Композиция и агрегация ---");
        Student ivanov = new Student(101, "Иванов И.И.", "ГБ-101", false);
        Course programming = new Course("Программирование", 2);
        Enrollment enrollment = new Enrollment(ivanov, programming);
        enrollment.processEnrollment();
        enrollment = null; // запись больше не нужна, студент и курс живут дальше
        System.out.println("Студент после удаления записи: " + ivanov);

        System.out.println("\n--- Проверка правил ---");
        Student sidorov = new Student(201, "Сидоров С.С.", "ГБ-201", true);
        new Enrollment(sidorov, programming).processEnrollment();
        sidorov.transferToNextCourse();
        Course databases = new Course("Базы данных", 1);
        new Enrollment(ivanov, databases).processEnrollment();
        new Enrollment(ivanov, databases).processEnrollment();

        System.out.println("\n--- Демонстрация 1: ссылки и копии ---");
        Student first = new Student(301, "Петров П.П.", "ГБ-301", false);
        Student second = first; // копируется ссылка, а не объект
        second.setHasDebt(true);
        System.out.println("Менялся через second, смотрим first: " + first);
        System.out.println("first == second: " + (first == second));

        System.out.println("\n--- Демонстрация 2: освобождение ресурса (try-with-resources) ---");
        try (EnrollmentJournal journal = new EnrollmentJournal("Журнал выдачи записей")) {
            journal.add(new Enrollment(ivanov, programming));
            System.out.println("Работа внутри блока try.");
        }
        System.out.println("Блок try закончился: журнал уже закрыт.");

        System.out.println("\n--- Демонстрация 3: сборщик мусора ---");
        createTemporaryCourse();
        System.out.println("Метод вернул управление, но сообщения об уничтожении ещё нет: объект просто стал недостижим.");
        System.gc();
        Thread.sleep(500);
        System.out.println("Конец программы.");
    }
}
