package deanery;

/** Запись на курс. Студента и курс не создаёт, а получает готовыми (агрегация). */
public class Enrollment {
    private final Student student;
    private final Course course;

    public Enrollment(Student student, Course course) {
        this.student = student;
        this.course = course;
    }

    public Student getStudent() {
        return student;
    }

    public Course getCourse() {
        return course;
    }

    /** Правило: нельзя записать должника и нельзя записать на курс без мест. */
    public boolean processEnrollment() {
        if (student.hasDebt()) {
            System.out.println("Отказ: студент " + student.getFullName()
                    + " не может быть записан (есть задолженность).");
            return false;
        }
        if (!course.hasFreeSeats()) {
            System.out.println("Отказ: на курс " + course.getTitle() + " нет свободных мест.");
            return false;
        }
        course.enrollStudent();
        System.out.println("Успех: студент " + student.getFullName() + " записан на курс " + course.getTitle() + ".");
        return true;
    }

    @Override
    public String toString() {
        return "Запись{" + student.getFullName() + " -> " + course.getTitle() + "}";
    }
}
