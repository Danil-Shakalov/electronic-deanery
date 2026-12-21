package deanery;

/** Мягкая политика: деканат разрешил записывать должников, мест это не отменяет. */
public final class LenientPolicy implements AdmissionPolicy {
    @Override
    public void check(Enrollable who, BaseCourse course) throws EnrollmentException {
        if (who.hasDebt()) {
            System.out.println("Предупреждение: у " + who.enrolleeName()
                    + " долг, но мягкая политика разрешает запись.");
        }
        if (!course.hasFreeSeats(who.headCount())) {
            throw new NoSeatsException(course.getTitle());
        }
    }

    @Override
    public String name() {
        return "мягкая";
    }
}
