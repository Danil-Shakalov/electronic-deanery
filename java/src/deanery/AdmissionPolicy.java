package deanery;

/** Интерфейс объекта поведения: правила допуска к записи. */
public interface AdmissionPolicy {
    void check(Enrollable who, BaseCourse course) throws EnrollmentException;

    String name();
}
