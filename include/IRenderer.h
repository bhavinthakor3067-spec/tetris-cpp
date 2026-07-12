#pragma once

#include "Board.h"
#include "Common.h"
#include "Tetromino.h"

#include <string>

// =============================================================================
// IRenderer  --  abstract output sink.
//
// Mirrors IInputHandler on the output side: Game only ever talks to "some
// renderer", so a headless/unit-test build can substitute a no-op renderer,
// and a future graphical front-end can implement this same interface.
// =============================================================================

class IRenderer {
public:
    virtual ~IRenderer() = default;

    virtual void render(const Board& board,
                         const Tetromino& current, int pieceX, int pieceY,
                         const Tetromino& next,
                         const std::string& playerName,
                         const ScoreSnapshot& scores) = 0;
};
