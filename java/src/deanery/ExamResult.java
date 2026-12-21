package deanery;

/** Итог экзамена: ровно один из трёх видов (аналог std::variant). */
public sealed interface ExamResult permits ExamResult.Score, ExamResult.PassFail, ExamResult.Absent {
    record Score(int points) implements ExamResult {
    }

    record PassFail(boolean passed) implements ExamResult {
    }

    record Absent() implements ExamResult {
    }

    /** Аналог std::visit: ветка выбирается по настоящему типу значения. */
    static String describe(ExamResult result) {
        if (result instanceof Score score) {
            return "оценка " + score.points();
        } else if (result instanceof PassFail passFail) {
            return passFail.passed() ? "зачёт" : "незачёт";
        } else {
            return "неявка";
        }
    }

    static boolean isDebt(ExamResult result) {
        if (result instanceof Score score) {
            return score.points() < 3;
        } else if (result instanceof PassFail passFail) {
            return !passFail.passed();
        }
        return true;
    }
}
