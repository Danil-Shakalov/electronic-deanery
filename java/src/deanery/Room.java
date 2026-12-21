package deanery;

/** Аудитория. Одну аудиторию могут делить несколько групп. */
public class Room {
    private final String number;
    private int capacity;

    public Room(String number, int capacity) {
        this.number = number;
        this.capacity = capacity;
    }

    public String getNumber() {
        return number;
    }

    public int getCapacity() {
        return capacity;
    }

    public void setCapacity(int capacity) {
        this.capacity = capacity;
    }
}
