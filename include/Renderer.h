#pragma once

#include "IRenderer.h"

// =============================================================================
// AnsiRenderer  --  single flicker-free frame draw using ANSI escape codes.
// =============================================================================

class AnsiRenderer final : public IRenderer {
public:
    AnsiRenderer();
    ~AnsiRenderer() override;

    AnsiRenderer(const AnsiRenderer&) = delete;
    AnsiRenderer& operator=(const AnsiRenderer&) = delete;

    void render(const Board& board,
                const Tetromino& current, int pieceX, int pieceY,
                const Tetromino& next,
                const std::string& playerName,
                const ScoreSnapshot& scores) override;

private:
    static void enableAnsiSupport();
};
