package deanery;

import java.util.ArrayList;
import java.util.LinkedList;
import java.util.List;
import java.util.Map;
import java.util.TreeMap;
import java.util.function.Predicate;

/** Деканат хранит курсы, очередь ожидания и результаты экзаменов в коллекциях. */
public class Deanery {
    private final List<BaseCourse> courses = new ArrayList<>();      // доступ по номеру
    private final LinkedList<String> waitlist = new LinkedList<>();  // частое удаление из середины
    private final Map<String, ExamResult> results = new TreeMap<>(); // быстрый поиск по ключу
    private Predicate<BaseCourse> visibleRule = course -> true;      // поведение в поле
    private int checkedCount;

    public List<BaseCourse> courses() {
        return courses;
    }

    public LinkedList<String> waitlist() {
        return waitlist;
    }

    public Map<String, ExamResult> results() {
        return results;
    }

    public void setVisibleRule(Predicate<BaseCourse> rule) {
        this.visibleRule = rule;
    }

    public int getCheckedCount() {
        return checkedCount;
    }

    /** Лямбда использует this: меняет поле checkedCount и читает visibleRule. */
    public long countVisible() {
        return courses.stream().filter(course -> {
            checkedCount++;
            return visibleRule.test(course);
        }).count();
    }
}
