package deanery;

public class NoSeatsException extends EnrollmentException {
    public NoSeatsException(String courseTitle) {
        super("На курс «" + courseTitle + "» нет свободных мест");
    }
}
