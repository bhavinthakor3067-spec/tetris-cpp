#include "Tetromino.h"

#include <random>

const Tetromino::Shape& Tetromino::baseShapeFor(TetrominoType type) {
    // One static table shared by every instance instead of re-copying all
    // 7 shapes into every Tetromino object created.
    static const std::array<Shape, static_cast<size_t>(TetrominoType::Count)> table{{
        {{1, 1, 1, 1}},             // I
        {{1, 1}, {1, 1}},           // O
        {{0, 1, 0}, {1, 1, 1}},     // T
        {{0, 1, 1}, {1, 1, 0}},     // S
        {{1, 1, 0}, {0, 1, 1}},     // Z
        {{1, 0, 0}, {1, 1, 1}},     // J
        {{0, 0, 1}, {1, 1, 1}}      // L
    }};

    return table[static_cast<size_t>(type)];
}

Tetromino::Shape Tetromino::rotateMatrixClockwise(const Shape& mat) {
    const int rows = static_cast<int>(mat.size());
    const int cols = static_cast<int>(mat[0].size());
    Shape result(cols, std::vector<int>(rows));

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            result[j][rows - i - 1] = mat[i][j];

    return result;
}

Tetromino::Shape Tetromino::rotateMatrixCounterClockwise(const Shape& mat) {
    const int rows = static_cast<int>(mat.size());
    const int cols = static_cast<int>(mat[0].size());
    Shape result(cols, std::vector<int>(rows));

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            result[cols - j - 1][i] = mat[i][j];

    return result;
}

Tetromino Tetromino::random() {
    // A properly-seeded Mersenne Twister instead of rand()/srand(), which is
    // low quality and (with a single global seed) awkward to reason about.
    static std::mt19937 rng{std::random_device{}()};
    static std::uniform_int_distribution<int> dist(
        0, static_cast<int>(TetrominoType::Count) - 1);

    return Tetromino(static_cast<TetrominoType>(dist(rng)));
}

std::ostream& operator<<(std::ostream& os, const Tetromino& t) {
    static const char* names[] = {"I", "O", "T", "S", "Z", "J", "L"};
    os << names[static_cast<size_t>(t.type_)] << " [" << t.rows() << "x" << t.cols() << "]";
    return os;
}
