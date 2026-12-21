package deanery;

/** Класс из того же пакета читает поле value напрямую: как friend, но для всего пакета сразу. */
public final class CreditsReport {
    private CreditsReport() {
    }

    public static String format(Credits credits) {
        return "[нагрузка: " + credits.value + "]";
    }
}
