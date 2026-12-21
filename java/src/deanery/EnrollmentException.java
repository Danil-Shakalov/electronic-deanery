package deanery;

/** Общий предок ошибок деканата: нарушение правила предметной области. */
public class EnrollmentException extends Exception {
    public EnrollmentException(String message) {
        super(message);
    }
}
