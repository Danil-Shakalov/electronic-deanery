package deanery;

/** Зачётные единицы. Неизменяемый значимый класс. В Java нет перегрузки операторов, поэтому plus и times. */
public final class Credits implements Comparable<Credits> {
    final int value; // доступ в пределах пакета: ближайший аналог friend из C++

    public Credits(int value) {
        this.value = value;
    }

    public int getValue() {
        return value;
    }

    /** Аналог operator+ из C++. */
    public Credits plus(Credits other) {
        return new Credits(value + other.value);
    }

    /** Аналог operator* из C++. */
    public Credits times(int factor) {
        return new Credits(value * factor);
    }

    @Override
    public boolean equals(Object other) {
        return other instanceof Credits credits && credits.value == value;
    }

    @Override
    public int hashCode() {
        return Integer.hashCode(value);
    }

    @Override
    public int compareTo(Credits other) {
        return Integer.compare(value, other.value);
    }

    @Override
    public String toString() {
        return value + " з.е.";
    }
}
