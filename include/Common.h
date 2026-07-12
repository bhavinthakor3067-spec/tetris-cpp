#pragma once

// =============================================================================
// Common.h  --  shared enums, small value types, and free helper functions
//               used across the whole project.
// =============================================================================

/// The 7 classic tetromino shapes.
enum class TetrominoType {
    I, O, T, S, Z, J, L,
    Count // sentinel, always keep last -> used to size arrays / pick randomly
};

/// Every action the player can trigger, independent of *which key* produced
/// it. The input layer's only job is to translate a raw keypress into one of
/// these; nothing above the input layer ever looks at a raw character code
/// again (see IInputHandler).
enum class Action {
    None,
    MoveLeft,
    MoveRight,
    SoftDrop,   // move down one row faster than gravity
    HardDrop,   // slam to the bottom instantly
    RotateCW,
    RotateCCW,
    Quit
};

/// Difficulty just controls how fast gravity pulls the piece down.
enum class Difficulty { Easy = 1, Medium = 2, Hard = 3 };

/// Returns the gravity tick interval (ms) for a difficulty level.
inline int gravityIntervalMs(Difficulty difficulty) {
    switch (difficulty) {
        case Difficulty::Hard:   return 200;
        case Difficulty::Easy:   return 400;
        case Difficulty::Medium:
        default:                  return 300;
    }
}

/// Aggregates every number the HUD needs to show in one place, rather than
/// passing three loose ints around every call site. Also gives us a single,
/// well-defined spot to add e.g. a "level" field later without touching
/// every function signature that currently takes (score, maxScore).
struct ScoreSnapshot {
    int currentScore   = 0;
    int playerBestScore = 0;
    int globalBestScore = 0;
};
