package deanery;

/** Множественное наследование: класс BasePerson и интерфейс Enrollable. */
public class Student extends BasePerson implements Enrollable {
    private boolean hasDebt;
    private final Gradebook gradebook;
    private Credits load = new Credits(0);

    public Student(long id, String fullName, String gradebookNumber, boolean hasDebt) {
        super(id, fullName); // вызов конструктора базового класса
        this.hasDebt = hasDebt;
        this.gradebook = new Gradebook(gradebookNumber, 1);
        System.out.println("[Конструктор] Student " + fullName);
    }

    /** Конструктор копирования: глубокая копия, зачётка копируется. */
    public Student(Student other) {
        super(other.getId(), other.fullName);
        this.hasDebt = other.hasDebt;
        this.gradebook = new Gradebook(other.gradebook.getNumber(), other.gradebook.getCurrentSemester());
    }

    @Override
    public boolean hasDebt() {
        return hasDebt;
    }

    @Override
    public String enrolleeName() {
        return fullName;
    }

    @Override
    public int headCount() {
        return 1;
    }

    /** static: метод выбирается при компиляции по типу ссылки (раннее связывание). */
    public static String title() {
        return "Студент";
    }

    public void setHasDebt(boolean hasDebt) {
        this.hasDebt = hasDebt;
    }

    public Credits getLoad() {
        return load;
    }

    public void addLoad(Credits credits) {
        load = load.plus(credits);
    }

    public Gradebook getGradebook() {
        return gradebook;
    }

    /** Бросает DebtException, если у студента долг. */
    public void transferToNextCourse() throws DebtException {
        if (hasDebt) {
            throw new DebtException(fullName);
        }
        gradebook.advanceSemester();
        System.out.println(fullName + " переведён. Текущий семестр: " + gradebook.getCurrentSemester());
    }

    @Override
    public String role() {
        return "Студент";
    }

    /** Дополняет описание базового класса: вызывает super.describe(). */
    @Override
    public String describe() {
        return super.describe() + ", зачётка " + gradebook.getNumber() + ", семестр "
                + gradebook.getCurrentSemester() + (hasDebt ? ", есть долг" : "");
    }
}
