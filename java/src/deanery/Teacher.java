package deanery;

import java.util.ArrayList;
import java.util.List;

/** Преподаватель. Наследовать дальше не нужно, поэтому final. */
public final class Teacher extends BasePerson {
    private final List<String> courseTitles = new ArrayList<>();

    public Teacher(long id, String fullName) {
        super(id, fullName);
        System.out.println("[Конструктор] Teacher " + fullName);
    }

    // Перегрузка: один метод с разными параметрами, версию выбирает компилятор
    public void takeCourse(BaseCourse course) {
        courseTitles.add(course.getTitle());
    }

    public void takeCourse(String title) {
        courseTitles.add(title);
    }

    @Override
    public String role() {
        return "Преподаватель";
    }

    /** Заменяет описание базового класса целиком: super.describe() не вызывается. */
    @Override
    public String describe() {
        return "Преподаватель " + shortName() + ", ведёт курсов: " + courseTitles.size() + " " + courseTitles;
    }
}
