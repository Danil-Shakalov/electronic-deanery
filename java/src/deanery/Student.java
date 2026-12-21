package deanery;

/** Студент. Зачётную книжку создаёт сам (композиция) и наружу не отдаёт. */
public class Student {
    private final long id;
    private final String fullName;
    private boolean hasDebt;
    private final Gradebook gradebook;

    public Student(long id, String fullName, String gradebookNumber, boolean hasDebt) {
        this.id = id;
        this.fullName = fullName;
        this.hasDebt = hasDebt;
        // Композиция: часть создаётся внутри конструктора целого.
        this.gradebook = new Gradebook(gradebookNumber, 1);
    }

    public long getId() {
        return id;
    }

    public String getFullName() {
        return fullName;
    }

    public boolean hasDebt() {
        return hasDebt;
    }

    public void setHasDebt(boolean hasDebt) {
        this.hasDebt = hasDebt;
    }

    public String getGradebookNumber() {
        return gradebook.getNumber();
    }

    public int getSemester() {
        return gradebook.getCurrentSemester();
    }

    /** Правило: студент с задолженностью не может быть переведён. */
    public boolean transferToNextCourse() {
        if (hasDebt) {
            System.out.println("Отказ: студент " + fullName + " имеет задолженность, перевод невозможен.");
            return false;
        }
        gradebook.advanceSemester();
        System.out.println("Студент " + fullName + " переведён. Текущий семестр: " + gradebook.getCurrentSemester());
        return true;
    }

    @Override
    public String toString() {
        return "Студент{id=" + id + ", " + fullName + ", долг=" + (hasDebt ? "да" : "нет")
                + ", " + gradebook + "}";
    }
}
