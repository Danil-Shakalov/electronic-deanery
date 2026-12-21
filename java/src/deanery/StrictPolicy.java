package deanery;

/** Строгая политика: должников не записываем. */
public final class StrictPolicy implements AdmissionPolicy {
    @Override
    public void check(Enrollable who, BaseCourse course) throws EnrollmentException {
        if (who.hasDebt()) {
            throw new DebtException(who.enrolleeName());
        }
        if (!course.hasFreeSeats(who.headCount())) {
            throw new NoSeatsException(course.getTitle());
        }
    }

    @Override
    public String name() {
        return "строгая";
    }
}
