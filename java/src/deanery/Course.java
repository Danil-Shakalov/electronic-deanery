package deanery;

import java.lang.ref.Cleaner;

/** Учебный курс с ограниченным числом мест. */
public class Course {
    private static final Cleaner CLEANER = Cleaner.create();

    private final String title;
    private final int maxSeats;
    private int enrolledCount;

    public Course(String title, int maxSeats) {
        this.title = title;
        this.maxSeats = maxSeats;
        // Деструктора нет: просим сборщик мусора сообщить, когда объект будет собран.
        CLEANER.register(this, new CollectedNotice(title));
    }

    public String getTitle() {
        return title;
    }

    public int getMaxSeats() {
        return maxSeats;
    }

    public int getEnrolledCount() {
        return enrolledCount;
    }

    public boolean hasFreeSeats() {
        return enrolledCount < maxSeats;
    }

    public void enrollStudent() {
        if (hasFreeSeats()) {
            enrolledCount++;
        }
    }

    @Override
    public String toString() {
        return "Курс{" + title + ", занято " + enrolledCount + "/" + maxSeats + "}";
    }

    /** Действие очистки не должно ссылаться на сам объект, иначе он никогда не соберётся. */
    private static final class CollectedNotice implements Runnable {
        private final String courseTitle;

        CollectedNotice(String courseTitle) {
            this.courseTitle = courseTitle;
        }

        @Override
        public void run() {
            System.out.println("[Сборщик мусора] Курс " + courseTitle + " уничтожен.");
        }
    }
}
