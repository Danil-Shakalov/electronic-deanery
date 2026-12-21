package deanery;

/** Элективная дисциплина по выбору. final: наследовать дальше смысла нет. */
public final class ElectiveCourse extends BaseCourse {
    public ElectiveCourse(String title, int credits, int maxSeats) {
        super(title, credits, maxSeats);
        System.out.println("[Конструктор] ElectiveCourse «" + title + "»");
    }

    public ElectiveCourse(ElectiveCourse other) {
        super(other);
    }

    @Override
    public String kind() {
        return "Элективная";
    }

    @Override
    public boolean canBeDropped() {
        return true;
    }

    @Override
    public BaseCourse copy() {
        return new ElectiveCourse(this);
    }

    @Override
    public String describe() {
        return kind() + " дисциплина «" + title + "» (по выбору, " + credits + " з.е.)";
    }
}
