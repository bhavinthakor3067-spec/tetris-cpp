#pragma once

#include "Board.h"
#include "Common.h"
#include "IInputHandler.h"
#include "IRenderer.h"
#include "Tetromino.h"

#include <memory>
#include <string>

// =============================================================================
// Game  --  orchestrates one full playthrough.
//
// Depends only on the IInputHandler / IRenderer *interfaces*, not on any
// concrete terminal implementation (dependency injection via constructor
// parameters). That decoupling is what makes it possible to compile and run
// this class against a scripted fake input handler and a no-op renderer in
// a unit test, with zero changes to Game itself.
// =============================================================================

class Game {
public:
    Game(std::string playerName,
         Difficulty difficulty,
         std::unique_ptr<IInputHandler> input,
         std::unique_ptr<IRenderer> renderer);

    /// Runs the game loop until the player loses or quits. Returns the score
    /// achieved this round. Also persists the result to ScoreManager.
    int run();

private:
    bool tryMove(int dx, int dy);
    void tryRotate(bool clockwise);
    void hardDrop();
    void lockCurrentPiece();
    void spawnPiece();
    void handleAction(Action action);
    ScoreSnapshot currentScores() const;

    std::string playerName_;
    Board board_;
    Tetromino current_;
    Tetromino next_;
    int pieceX_ = 0;
    int pieceY_ = 0;
    int score_ = 0;
    Difficulty difficulty_;
    bool gameOver_ = false;

    std::unique_ptr<IInputHandler> input_;
    std::unique_ptr<IRenderer> renderer_;
};
