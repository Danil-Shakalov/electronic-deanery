package deanery;

public class DebtException extends EnrollmentException {
    public DebtException(String who) {
        super("У " + who + " есть задолженность");
    }
}
