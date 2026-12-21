package deanery;

import java.util.Objects;

/** Абстрактный базовый класс учебных курсов. */
public abstract class BaseCourse implements Comparable<BaseCourse> {
    private static int createdCount = 0; // статическое поле

    private final int code;
    private final int maxSeats;
    private int enrolledCount;
    private final Syllabus syllabus;
    // protected: нужны наследникам для своих описаний
    protected final String title;
    protected final int credits;

    protected BaseCourse(String title, int credits, int maxSeats) {
        if (credits <= 0 || maxSeats < 0) {
            throw new IllegalArgumentException("Курс «" + title + "»: неверные зачётные единицы или число мест");
        }
        this.code = nextCode();
        this.title = title;
        this.credits = credits;
        this.maxSeats = maxSeats;
        this.syllabus = new Syllabus();
        System.out.println("[Конструктор] BaseCourse #" + code + " «" + title + "»");
    }

    /** Конструктор копирования: глубокая копия, программа курса копируется. */
    protected BaseCourse(BaseCourse other) {
        this.code = nextCode();
        this.title = other.title;
        this.credits = other.credits;
        this.maxSeats = other.maxSeats;
        this.enrolledCount = other.enrolledCount;
        this.syllabus = new Syllabus(other.syllabus);
        System.out.println("[Копирование] BaseCourse #" + other.code + " -> #" + code);
    }

    private static int nextCode() { // статический метод: генератор номеров
        return ++createdCount;
    }

    public static int getCreatedCount() {
        return createdCount;
    }

    public int getCode() {
        return code;
    }

    public String getTitle() {
        return title;
    }

    public int getCredits() {
        return credits;
    }

    public int getMaxSeats() {
        return maxSeats;
    }

    public int getEnrolledCount() {
        return enrolledCount;
    }

    public boolean hasFreeSeats(int needed) {
        return enrolledCount + needed <= maxSeats;
    }

    public void enrollHeads(int count) throws NoSeatsException {
        if (!hasFreeSeats(count)) {
            throw new NoSeatsException(title);
        }
        enrolledCount += count;
    }

    /** Порядок книг по названию: стандартный интерфейс Comparable. */
    @Override
    public int compareTo(BaseCourse other) {
        return title.compareTo(other.title);
    }

    public Syllabus getSyllabus() {
        return syllabus;
    }

    /** Курс передаёт себя преподавателю через this. */
    public void assignTo(Teacher teacher) {
        teacher.takeCourse(this);
    }

    public abstract String kind();

    public abstract boolean canBeDropped();

    /** Аналог Clone() из C++: глубокая копия через конструктор копирования наследника. */
    public abstract BaseCourse copy();

    public String describe() {
        return "Курс #" + code + " «" + title + "», " + credits + " з.е., занято " + enrolledCount + "/" + maxSeats;
    }

    @Override
    public boolean equals(Object other) {
        if (this == other) {
            return true;
        }
        if (!(other instanceof BaseCourse)) {
            return false;
        }
        BaseCourse course = (BaseCourse) other;
        return title.equals(course.title) && kind().equals(course.kind());
    }

    @Override
    public int hashCode() {
        return Objects.hash(title, kind());
    }

    @Override
    public String toString() {
        return describe();
    }
}
