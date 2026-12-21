package deanery;

public class Student extends BasePerson {
    private boolean hasDebt;
    private final Gradebook gradebook;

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

    public boolean hasDebt() {
        return hasDebt;
    }

    public void setHasDebt(boolean hasDebt) {
        this.hasDebt = hasDebt;
    }

    public Gradebook getGradebook() {
        return gradebook;
    }

    public void transferToNextCourse() {
        if (hasDebt) {
            System.out.println("Отказ: " + fullName + " имеет задолженность, перевод невозможен.");
            return;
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
