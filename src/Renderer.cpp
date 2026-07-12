#include "Renderer.h"

#include <iostream>
#include <sstream>

#if defined(_WIN32) || defined(_WIN64)
    #include <windows.h>

    // Older MinGW / Code::Blocks bundled Windows SDK headers don't define
    // this constant (it was added later). Define it ourselves if missing --
    // its value is fixed by the Windows API and never changes.
    #ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
        #define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
    #endif
#endif

AnsiRenderer::AnsiRenderer() {
    enableAnsiSupport();
    std::cout << "\x1b[2J"   // clear screen ONCE
              << "\x1b[?25l" // hide the blinking terminal cursor
              << std::flush;
}

AnsiRenderer::~AnsiRenderer() {
    std::cout << "\x1b[?25h" << std::flush; // restore the cursor on exit
}

void AnsiRenderer::enableAnsiSupport() {
#if defined(_WIN32) || defined(_WIN64)
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(hOut, &mode);
    SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif
}

void AnsiRenderer::render(const Board& board,
                           const Tetromino& current, int pieceX, int pieceY,
                           const Tetromino& next,
                           const std::string& playerName,
                           const ScoreSnapshot& scores) {
    // Draw onto a scratch copy of the grid so the board itself stays clean.
    auto cells = board.grid();
    const auto& shape = current.shape();
    for (int i = 0; i < current.rows(); ++i) {
        for (int j = 0; j < current.cols(); ++j) {
            if (shape[i][j]) {
                cells[pieceY + i][pieceX + j] = shape[i][j];
            }
        }
    }

    std::ostringstream frame;
    frame << "\x1b[H"; // cursor home, NOT a screen clear -> no flicker

    frame << "<><><><><><><><><><><><>\n";

    const int height = board.height();
    const int width = board.width();

    for (int row = 0; row < height; ++row) {
        frame << "<>";
        for (int col = 0; col < width; ++col) {
            frame << (cells[row][col] ? "# " : "  ");
        }
        frame << "<>";

        // Side panel: controls, player info, next-piece preview, scores.
        switch (row) {
            case 1:  frame << "      --------------------------------------"; break;
            case 2:  frame << "      | Left/A : Move Left | Right/D : Move Right |"; break;
            case 3:  frame << "      | Down/S : Soft Drop | Up/E/W  : Rotate CW  |"; break;
            case 4:  frame << "      | Q : Rotate CCW     | Space   : Hard Drop  |"; break;
            case 5:  frame << "      | Esc : Quit                                |"; break;
            case 6:  frame << "      --------------------------------------"; break;
            case 8:  frame << "      Next piece:"; break;
            case 9: case 10: case 11: {
                frame << "        ";
                int previewRow = row - 9;
                if (previewRow < next.rows()) {
                    for (int c = 0; c < next.cols(); ++c) {
                        frame << (next.shape()[previewRow][c] ? "# " : "  ");
                    }
                }
                break;
            }
            case 13: frame << "      " << playerName << "'s Score : " << scores.currentScore; break;
            case 14: frame << "      Your Best Score  : " << scores.playerBestScore; break;
            case 15: frame << "      Global Best Score: " << scores.globalBestScore; break;
            default: break;
        }

        frame << "\x1b[K\n"; // erase to end of line -> clears stale leftovers
    }

    frame << "<><><><><><><><><><><><>\x1b[K\n" << std::flush;
    std::cout << frame.str();
}
