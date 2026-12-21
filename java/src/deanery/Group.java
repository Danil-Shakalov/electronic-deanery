package deanery;

import java.util.ArrayList;
import java.util.List;

/** Учебная группа. Копия делит аудиторию с оригиналом (поверхностная копия). */
public class Group implements Enrollable {
    private String name;
    private final Room room;
    private final List<Student> students = new ArrayList<>();

    public Group(String name, Room room) {
        this.name = name;
        this.room = room;
    }

    /** Поверхностная копия: ссылка на Room копируется, сам Room — общий. */
    public Group(Group other) {
        this.name = other.name;
        this.room = other.room;
        this.students.addAll(other.students);
    }

    public void addStudent(Student student) {
        students.add(student);
    }

    public void rename(String name) {
        this.name = name;
    }

    public Room getRoom() {
        return room;
    }

    @Override
    public String enrolleeName() {
        return "группа " + name;
    }

    @Override
    public int headCount() {
        return students.size();
    }

    @Override
    public boolean hasDebt() {
        return students.stream().anyMatch(Student::hasDebt);
    }

    /** Перегрузка поиска: по номеру. */
    public Student find(long id) {
        return students.stream().filter(s -> s.getId() == id).findFirst().orElse(null);
    }

    /** Перегрузка поиска: по фамилии. */
    public Student find(String surname) {
        return students.stream().filter(s -> s.getFullName().startsWith(surname)).findFirst().orElse(null);
    }

    public String describe() {
        return "Группа " + name + ", студентов: " + students.size() + ", аудитория " + room.getNumber()
                + " (мест " + room.getCapacity() + ")";
    }
}
