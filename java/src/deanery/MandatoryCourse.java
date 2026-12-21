package deanery;

/** Обязательная дисциплина: от неё нельзя отказаться. */
public class MandatoryCourse extends BaseCourse {
    public MandatoryCourse(String title, int credits, int maxSeats) {
        super(title, credits, maxSeats);
        System.out.println("[Конструктор] MandatoryCourse «" + title + "»");
    }

    public MandatoryCourse(MandatoryCourse other) {
        super(other);
    }

    @Override
    public String kind() {
        return "Обязательная";
    }

    @Override
    public boolean canBeDropped() {
        return false;
    }

    @Override
    public BaseCourse copy() {
        return new MandatoryCourse(this);
    }

    @Override
    public String describe() {
        return super.describe() + "; " + kind() + ", отказаться нельзя";
    }
}
