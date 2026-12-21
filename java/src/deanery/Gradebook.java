package deanery;

/** Зачётная книжка. Является частью студента (композиция). */
public class Gradebook {
    private final String number;
    private int currentSemester;

    public Gradebook(String number, int currentSemester) {
        this.number = number;
        this.currentSemester = currentSemester;
    }

    public String getNumber() {
        return number;
    }

    public int getCurrentSemester() {
        return currentSemester;
    }

    public void advanceSemester() {
        currentSemester++;
    }

    @Override
    public String toString() {
        return "Зачётка " + number + " (семестр " + currentSemester + ")";
    }
}
