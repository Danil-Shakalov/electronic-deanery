package deanery;

import java.util.Objects;

/** Абстрактный базовый класс: человек в деканате. */
public abstract class BasePerson {
    private final long id;
    // protected: нужно наследникам, остальной код читает через getFullName()
    protected final String fullName;

    protected BasePerson(long id, String fullName) {
        this.id = id;
        this.fullName = fullName;
        System.out.println("[Конструктор] BasePerson " + fullName);
    }

    public long getId() {
        return id;
    }

    public String getFullName() {
        return fullName;
    }

    /** «Иванов Иван Иванович» -> «Иванов И.И.» */
    public String shortName() {
        String[] parts = fullName.split(" ");
        StringBuilder result = new StringBuilder(parts[0]);
        for (int i = 1; i < parts.length; i++) {
            result.append(i == 1 ? " " : "").append(parts[i].charAt(0)).append('.');
        }
        return result.toString();
    }

    /** static-метод не переопределяется, а скрывается: раннее связывание. */
    public static String title() {
        return "Человек";
    }

    public abstract String role();

    public String describe() {
        return role() + " #" + id + " " + fullName;
    }

    @Override
    public boolean equals(Object other) {
        if (this == other) {
            return true;
        }
        if (other == null || getClass() != other.getClass()) {
            return false;
        }
        return id == ((BasePerson) other).id;
    }

    @Override
    public int hashCode() {
        return Objects.hash(id);
    }

    @Override
    public String toString() {
        return describe();
    }
}
