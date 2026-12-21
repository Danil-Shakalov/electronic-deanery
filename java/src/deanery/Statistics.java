package deanery;

import java.util.List;

public final class Statistics {
    private Statistics() {
    }

    /** Обобщённый метод с ограничением: принимает только числа (Integer, Double...), String не примет. */
    public static <T extends Number> double averageScore(List<T> scores) {
        double sum = 0;
        for (T score : scores) {
            sum += score.doubleValue();
        }
        return scores.isEmpty() ? 0 : sum / scores.size();
    }
}
