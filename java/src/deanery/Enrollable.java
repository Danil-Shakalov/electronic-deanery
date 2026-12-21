package deanery;

/** Интерфейс «можно записать на курс». Полей нет, только контракт. */
public interface Enrollable {
    String enrolleeName();

    int headCount();

    boolean hasDebt();
}
