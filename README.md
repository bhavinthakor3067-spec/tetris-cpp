# Terminal Tetris (C++17)

A dependency-free, cross-platform Tetris clone that runs directly in the
terminal using ANSI escape codes for flicker-free rendering. Built to
demonstrate clean object-oriented C++ design: separation of concerns,
interfaces + dependency injection, RAII, and a small persistent high-score
system, all with zero third-party libraries.

```
<><><><><><><><><><><><>      --------------------------------------
<>                    <>      | Left/A : Move Left | Right/D : Move Right |
<>        #           <>      | Down/S : Soft Drop | Up/E/W  : Rotate CW  |
<>       ##           <>      | Q : Rotate CCW     | Space   : Hard Drop  |
<>      ###           <>      | Esc : Quit                                |
<>                    <>      --------------------------------------
<>                    <>
<>                    <>      Next piece:
<>              ##    <>        ##
<>              ##    <>        ##
<>                    <>
<>                    <>      Player's Score    : 120
<>                    <>      Your Best Score   : 340
<>                    <>      Global Best Score : 890
<><><><><><><><><><><><>
```

## Features

- Classic 7-piece tetromino set with clockwise/counter-clockwise rotation
- Soft drop, hard drop, and difficulty-based gravity speed (Easy/Medium/Hard)
- Flicker-free ANSI rendering (redraws in place instead of clearing the
  screen every frame)
- Works on Windows, Linux, and macOS from the same source, via a thin
  platform-specific input layer
- Three-tier score tracking, persisted to disk between runs:
  - **Current score** — this round only
  - **Your best score** — this player's personal best, kept across sessions
  - **Global best score** — the all-time high score across every player on
    this machine
- No external dependencies — standard library only

## Architecture

The original single-file prototype has been split into a proper multi-file
project so each class has one clear responsibility:

| Component | Responsibility |
|---|---|
| `Tetromino` | Immutable shape data + rotation logic |
| `Board` | Grid state, collision detection, line clearing |
| `IInputHandler` / `TerminalInputHandler` | Translates raw keypresses into a platform-independent `Action` enum |
| `IRenderer` / `AnsiRenderer` | Draws one frame; knows nothing about game rules |
| `Game` | Orchestrates a single playthrough using whichever `IInputHandler`/`IRenderer` it's given |
| `ScoreManager` | Singleton service tracking current / player-best / global-best scores, with simple file persistence |
| `Screens` | Intro/outro banners and animations, kept out of the game loop |

**Design points worth calling out on a resume or in an interview:**

- **Dependency injection** — `Game` depends only on the `IInputHandler` and
  `IRenderer` *interfaces*, passed in via constructor (as `std::unique_ptr`).
  It has no idea whether input comes from a real terminal or a scripted test
  double, which is what makes the game loop unit-testable in principle
  without a real console attached.
- **RAII** — `TerminalInputHandler` puts the terminal into raw/non-blocking
  mode on construction and restores it on destruction, even if the program
  exits via an exception during stack unwinding.
- **Singleton via CRTP** — `ScoreManager` derives from a small reusable
  `Singleton<T>` template rather than hand-rolling its own
  `getInstance()`, so the same base could back future single-instance
  services without duplicating the thread-safe lazy-init boilerplate.
- **Encapsulation** — `Tetromino`'s constructor that takes an explicit shape
  is private; the only ways to get a new one are the public factory
  (`Tetromino::random()`) or a rotation method, so an invalid shape can never
  be constructed from outside the class.
- **Exception safety** — `Board` validates its dimensions and throws
  `std::invalid_argument` on nonsense input; `ScoreManager::save` throws
  `std::runtime_error` if the score file can't be written, and `main`
  catches that so a locked/read-only disk degrades gracefully instead of
  crashing the game.

## Building

### CMake (recommended)

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
./tetris        # or tetris.exe on Windows
```

### Direct g++ / clang++

```bash
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude src/*.cpp -o tetris
./tetris
```

Requires a C++17 compiler. No external libraries needed.

## Controls

| Key | Action |
|---|---|
| `A` / `←` | Move left |
| `D` / `→` | Move right |
| `S` / `↓` | Soft drop |
| `W` / `E` / `↑` | Rotate clockwise |
| `Q` | Rotate counter-clockwise |
| `Space` | Hard drop |
| `Esc` | Quit |

## Score persistence

Scores are saved to `tetris_scores.dat` next to the executable in a small
human-readable text format — no JSON library required:

```
GLOBAL 890
PLAYER Alice 340
PLAYER Bob 210
```

## Possible extensions

- Piece "hold" slot and 7-bag randomizer instead of pure uniform random
- Wall-kick rotation (SRS-style) instead of simple reject-if-invalid
- Configurable board size and key bindings via a config file
- Swap `ScoreManager`'s flat-file persistence for SQLite once the project
  needs multi-machine leaderboards

## License

MIT — see [LICENSE](LICENSE).
