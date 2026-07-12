#pragma once

#include "Common.h"

#include <array>
#include <ostream>
#include <vector>

// =============================================================================
// Tetromino  --  shape data + rotation, immutable value type.
//
// Demonstrates: encapsulation (private ctor forces use of factory methods),
// const-correctness, operator overloading, and a private nested static table
// shared by every instance instead of re-copying all 7 shapes each time one
// is constructed.
// =============================================================================

class Tetromino {
public:
    using Shape = std::vector<std::vector<int>>;

    explicit Tetromino(TetrominoType type = TetrominoType::I)
        : type_(type), shape_(baseShapeFor(type)) {}

    const Shape& shape() const { return shape_; }
    TetrominoType type() const { return type_; }

    int rows() const { return static_cast<int>(shape_.size()); }
    int cols() const { return shape_.empty() ? 0 : static_cast<int>(shape_[0].size()); }

    Tetromino rotatedClockwise() const {
        return Tetromino(type_, rotateMatrixClockwise(shape_));
    }

    Tetromino rotatedCounterClockwise() const {
        return Tetromino(type_, rotateMatrixCounterClockwise(shape_));
    }

    /// Value equality -- two tetrominoes are equal if they are the same type
    /// AND currently occupy the same rotation state.
    bool operator==(const Tetromino& other) const {
        return type_ == other.type_ && shape_ == other.shape_;
    }
    bool operator!=(const Tetromino& other) const { return !(*this == other); }

    /// Produces a uniformly random tetromino. Thread-safe on first call in
    /// C++11+ (static local initialization is guaranteed to run exactly
    /// once, even under concurrent callers).
    static Tetromino random();

    /// Lets a Tetromino be streamed straight into std::cout / a log file --
    /// handy for debugging piece generation without a debugger attached.
    friend std::ostream& operator<<(std::ostream& os, const Tetromino& t);

private:
    Tetromino(TetrominoType type, Shape shape) : type_(type), shape_(std::move(shape)) {}

    static const Shape& baseShapeFor(TetrominoType type);
    static Shape rotateMatrixClockwise(const Shape& mat);
    static Shape rotateMatrixCounterClockwise(const Shape& mat);

    TetrominoType type_;
    Shape shape_;
};
