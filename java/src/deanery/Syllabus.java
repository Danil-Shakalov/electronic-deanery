package deanery;

import java.util.ArrayList;
import java.util.List;

/** Рабочая программа курса. Вложенный объект курса. */
public class Syllabus {
    private final List<String> topics = new ArrayList<>();

    public Syllabus() {
    }

    /** Конструктор копирования: копирует и список тем. */
    public Syllabus(Syllabus other) {
        topics.addAll(other.topics);
    }

    public void addTopic(String topic) {
        topics.add(topic);
    }

    public String getTopic(int index) {
        return topics.get(index);
    }

    public void setTopic(int index, String topic) {
        topics.set(index, topic);
    }
}
