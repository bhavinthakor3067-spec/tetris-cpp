#pragma once

#include "Tetromino.h"

#include <stdexcept>
#include <vector>

// =============================================================================
// Board  --  grid state, collision detection, line clearing.
//
// Owns the only mutable piece of shared game state; every other class either
// asks it a question (isValidPosition) or hands it a command (lockPiece,
// clearFullRows). Keeping those two responsibilities on one object is what
// lets Game stay a thin orchestrator instead of a god-object.
// =============================================================================

class Board {
public:
    explicit Board(int width = 10, int height = 20)
        : width_(width), height_(height),
          grid_(height, std::vector<int>(width, 0)) {
        if (width <= 0 || height <= 0) {
            throw std::invalid_argument("Board dimensions must be positive");
        }
    }

    int width() const { return width_; }
    int height() const { return height_; }
    const std::vector<std::vector<int>>& grid() const { return grid_; }

    /// Would `piece` at grid position (x, y) fit without going out of bounds
    /// or overlapping an already-locked cell?
    bool isValidPosition(const Tetromino& piece, int x, int y) const {
        const auto& shape = piece.shape();

        for (int i = 0; i < piece.rows(); ++i) {
            for (int j = 0; j < piece.cols(); ++j) {
                if (!shape[i][j]) continue;

                const int gridX = x + j;
                const int gridY = y + i;

                const bool outOfBounds =
                    gridX < 0 || gridX >= width_ || gridY < 0 || gridY >= height_;
                if (outOfBounds) return false;

                if (grid_[gridY][gridX]) return false;
            }
        }
        return true;
    }

    /// Copies `piece`'s filled cells into the grid at (x, y). Assumes the
    /// position has already been validated by the caller via
    /// isValidPosition -- this keeps the hot path allocation-free instead of
    /// re-validating on every lock.
    void lockPiece(const Tetromino& piece, int x, int y) {
        const auto& shape = piece.shape();

        for (int i = 0; i < piece.rows(); ++i) {
            for (int j = 0; j < piece.cols(); ++j) {
                if (shape[i][j]) {
                    grid_[y + i][x + j] = shape[i][j];
                }
            }
        }
    }

    /// Removes every full row, shifts everything above it down, and returns
    /// how many rows were cleared (0-4) so the caller can score accordingly.
    int clearFullRows() {
        int cleared = 0;

        for (int row = height_ - 1; row >= 0; --row) {
            bool full = true;
            for (int col = 0; col < width_; ++col) {
                if (!grid_[row][col]) { full = false; break; }
            }

            if (full) {
                grid_.erase(grid_.begin() + row);
                grid_.insert(grid_.begin(), std::vector<int>(width_, 0));
                ++cleared;
                ++row; // re-check this row index, it now holds the row above it
            }
        }

        return cleared;
    }

private:
    int width_;
    int height_;
    std::vector<std::vector<int>> grid_;
};
