#include "Game.h"

#include "ScoreManager.h"

#include <algorithm>
#include <chrono>
#include <thread>

Game::Game(std::string playerName,
           Difficulty difficulty,
           std::unique_ptr<IInputHandler> input,
           std::unique_ptr<IRenderer> renderer)
    : playerName_(std::move(playerName)),
      board_(),
      current_(Tetromino::random()),
      next_(Tetromino::random()),
      difficulty_(difficulty),
      input_(std::move(input)),
      renderer_(std::move(renderer)) {
    pieceX_ = board_.width() / 2 - 1;
    pieceY_ = 0;
}

int Game::run() {
    using clock = std::chrono::steady_clock;

    const int inputPollMs = 30; // how often we check for a keypress
    const int gravityMs = gravityIntervalMs(difficulty_);
    auto lastGravityTick = clock::now();

    while (!gameOver_) {
        handleAction(input_->pollAction());

        auto now = clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            now - lastGravityTick).count();

        if (elapsed >= gravityMs) {
            if (!tryMove(0, 1)) {
                lockCurrentPiece();
            }
            lastGravityTick = now;
        }

        renderer_->render(board_, current_, pieceX_, pieceY_, next_,
                           playerName_, currentScores());

        std::this_thread::sleep_for(std::chrono::milliseconds(inputPollMs));
    }

    ScoreManager::instance().recordScore(playerName_, score_);
    return score_;
}

bool Game::tryMove(int dx, int dy) {
    if (board_.isValidPosition(current_, pieceX_ + dx, pieceY_ + dy)) {
        pieceX_ += dx;
        pieceY_ += dy;
        return true;
    }
    return false;
}

void Game::tryRotate(bool clockwise) {
    Tetromino rotated = clockwise ? current_.rotatedClockwise()
                                   : current_.rotatedCounterClockwise();

    if (board_.isValidPosition(rotated, pieceX_, pieceY_)) {
        current_ = rotated;
    }
}

void Game::hardDrop() {
    while (board_.isValidPosition(current_, pieceX_, pieceY_ + 1)) {
        ++pieceY_;
    }
    lockCurrentPiece();
}

void Game::lockCurrentPiece() {
    board_.lockPiece(current_, pieceX_, pieceY_);

    int linesCleared = board_.clearFullRows();
    // Classic-style scoring: rewards clearing multiple lines at once.
    static const int linePoints[] = {0, 10, 30, 50, 80};
    score_ += linePoints[std::min(linesCleared, 4)];

    spawnPiece();
}

void Game::spawnPiece() {
    current_ = next_;
    next_ = Tetromino::random();

    pieceX_ = board_.width() / 2 - 1;
    pieceY_ = 0;

    if (!board_.isValidPosition(current_, pieceX_, pieceY_)) {
        gameOver_ = true;
    }
}

void Game::handleAction(Action action) {
    switch (action) {
        case Action::MoveLeft:  tryMove(-1, 0); break;
        case Action::MoveRight: tryMove(1, 0);  break;
        case Action::SoftDrop:
            if (!tryMove(0, 1)) lockCurrentPiece();
            break;
        case Action::HardDrop:  hardDrop();       break;
        case Action::RotateCW:  tryRotate(true);  break;
        case Action::RotateCCW: tryRotate(false); break;
        case Action::Quit:      gameOver_ = true; break;
        case Action::None:
        default: break;
    }
}

ScoreSnapshot Game::currentScores() const {
    auto& manager = ScoreManager::instance();
    return ScoreSnapshot{
        score_,
        std::max(manager.playerBest(playerName_), score_),
        std::max(manager.globalBest(), score_)
    };
}
