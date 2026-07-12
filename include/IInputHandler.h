#pragma once

#include "Common.h"

// =============================================================================
// IInputHandler  --  abstract input source.
//
// Game depends on this interface, not on the concrete platform-specific
// class. That means the game loop can be unit-tested with a fake input
// source (feed it a scripted sequence of Actions) without ever touching a
// real terminal, and a future GUI/network front-end could plug in its own
// implementation without changing a single line of Game.
// =============================================================================

class IInputHandler {
public:
    virtual ~IInputHandler() = default;

    /// Non-blocking: returns Action::None immediately if nothing is waiting.
    virtual Action pollAction() = 0;
};
