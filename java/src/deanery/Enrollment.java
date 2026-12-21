package deanery;

/**
 * Запись на курс. Агрегация: заявителя и курс получает готовыми.
 * Поведение допуска — объект поведения AdmissionPolicy (динамическое конфигурирование).
 */
public class Enrollment {
    private final Enrollable enrollee;
    private final BaseCourse course;
    private AdmissionPolicy policy;
    private EnrollmentStatus status = EnrollmentStatus.SUBMITTED;

    public Enrollment(Enrollable enrollee, BaseCourse course, AdmissionPolicy policy) {
        this.enrollee = enrollee;
        this.course = course;
        this.policy = policy;
    }

    public void setPolicy(AdmissionPolicy policy) {
        this.policy = policy;
        System.out.println("Политика допуска заменена на «" + policy.name() + "».");
    }

    public EnrollmentStatus getStatus() {
        return status;
    }

    public void process() throws EnrollmentException {
        policy.check(enrollee, course);
        course.enrollHeads(enrollee.headCount());
        status = EnrollmentStatus.APPROVED;
        System.out.println("Успех: " + enrollee.enrolleeName() + " записан(а) на курс " + course.getTitle()
                + " [политика: " + policy.name() + "].");
    }
}
