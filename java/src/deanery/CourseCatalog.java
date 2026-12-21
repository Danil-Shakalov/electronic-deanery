package deanery;

import java.util.ArrayList;
import java.util.List;
import java.util.function.Function;
import java.util.function.Predicate;

/** Обобщённый класс: каталог курсов одного вида. Тип обязан быть наследником BaseCourse. */
public class CourseCatalog<T extends BaseCourse> {
    private final String name;
    private final List<T> courses = new ArrayList<>();

    public CourseCatalog(String name) {
        this.name = name;
    }

    public void add(T course) {
        courses.add(course);
    }

    public int size() {
        return courses.size();
    }

    public String getName() {
        return name;
    }

    public Credits totalCredits() {
        Credits total = new Credits(0);
        for (T course : courses) {
            total = total.plus(new Credits(course.getCredits()));
        }
        return total;
    }

    /** Обобщённый метод: свой параметр R, помимо T класса. */
    public <R> List<R> map(Function<? super T, ? extends R> mapper) {
        List<R> result = new ArrayList<>();
        for (T course : courses) {
            result.add(mapper.apply(course));
        }
        return result;
    }

    public List<T> select(Predicate<T> predicate) {
        List<T> result = new ArrayList<>();
        for (T course : courses) {
            if (predicate.test(course)) {
                result.add(course);
            }
        }
        return result;
    }
}
