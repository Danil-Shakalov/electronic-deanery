package deanery;

/** Запись на курс. Агрегация: студента и курс получает готовыми. */
public class Enrollment {
    private final Student student;
    private final BaseCourse course;

    public Enrollment(Student student, BaseCourse course) {
        this.student = student;
        this.course = course;
    }

    public boolean processEnrollment() {
        if (student.hasDebt()) {
            System.out.println("Отказ: " + student.getFullName() + " не может быть записан (есть задолженность).");
            return false;
        }
        if (!course.hasFreeSeats()) {
            System.out.println("Отказ: на курс " + course.getTitle() + " нет свободных мест.");
            return false;
        }
        course.enrollStudent();
        System.out.println("Успех: " + student.getFullName() + " записан на курс " + course.getTitle() + ".");
        return true;
    }
}
