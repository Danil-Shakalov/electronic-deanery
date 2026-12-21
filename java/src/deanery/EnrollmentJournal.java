package deanery;

import java.util.ArrayList;
import java.util.List;

/** Журнал записей. Освобождает «ресурс» в close(), который вызывает try-with-resources. */
public class EnrollmentJournal implements AutoCloseable {
    private final String name;
    private final List<String> lines = new ArrayList<>();

    public EnrollmentJournal(String name) {
        this.name = name;
        System.out.println("[Журнал] «" + name + "» открыт.");
    }

    public void add(Enrollment enrollment) {
        lines.add(enrollment.toString());
        System.out.println("[Журнал] добавлено: " + enrollment);
    }

    @Override
    public void close() {
        System.out.println("[Журнал] «" + name + "» закрыт, записей: " + lines.size() + ".");
        lines.clear();
    }
}
