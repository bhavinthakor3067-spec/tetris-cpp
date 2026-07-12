#pragma once

#include "IInputHandler.h"

#if defined(_WIN32) || defined(_WIN64)
    // conio.h's _kbhit()/_getch() are already non-blocking, so no raw-mode
    // bookkeeping is needed on Windows.
#else
    #include <termios.h>
#endif

// =============================================================================
// TerminalInputHandler  --  the ONLY place that knows raw key codes exist.
// Everything above it deals purely in `Action`.
//
// RAII: puts the terminal into raw non-blocking mode on construction
// (Linux/macOS), restores it on destruction, even if the game exits via an
// exception -- the destructor still runs during stack unwinding.
// =============================================================================

class TerminalInputHandler final : public IInputHandler {
public:
    TerminalInputHandler();
    ~TerminalInputHandler() override;

    TerminalInputHandler(const TerminalInputHandler&) = delete;
    TerminalInputHandler& operator=(const TerminalInputHandler&) = delete;

    Action pollAction() override;

private:
#if !defined(_WIN32) && !defined(_WIN64)
    termios originalTermios_{};
#endif
};
