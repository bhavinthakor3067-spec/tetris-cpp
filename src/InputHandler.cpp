#include "InputHandler.h"

#if defined(_WIN32) || defined(_WIN64)
    #include <conio.h>

    TerminalInputHandler::TerminalInputHandler() = default;
    TerminalInputHandler::~TerminalInputHandler() = default;

    Action TerminalInputHandler::pollAction() {
        if (!_kbhit()) return Action::None;

        int ch = _getch();

        // Arrow keys arrive as a two-byte sequence: a prefix (0 or 0xE0)
        // followed by the actual scan code. Both bytes must be consumed.
        if (ch == 0 || ch == 0xE0) {
            int scanCode = _getch();
            switch (scanCode) {
                case 72: return Action::RotateCW;   // Up
                case 80: return Action::SoftDrop;   // Down
                case 75: return Action::MoveLeft;   // Left
                case 77: return Action::MoveRight;  // Right
                default: return Action::None;
            }
        }

        switch (ch) {
            case 27:            return Action::Quit;   // Esc
            case 'a': case 'A': return Action::MoveLeft;
            case 'd': case 'D': return Action::MoveRight;
            case 's': case 'S': return Action::SoftDrop;
            case 'w': case 'W': return Action::RotateCW;
            case 'e': case 'E': return Action::RotateCW;
            case 'q': case 'Q': return Action::RotateCCW;
            case ' ':           return Action::HardDrop;
            default:            return Action::None;
        }
    }

#else // POSIX (Linux / macOS)

    #include <fcntl.h>
    #include <sys/select.h>
    #include <unistd.h>

    namespace {
        bool byteAvailable() {
            fd_set set;
            FD_ZERO(&set);
            FD_SET(STDIN_FILENO, &set);
            timeval timeout{0, 0}; // poll, don't block
            return select(STDIN_FILENO + 1, &set, nullptr, nullptr, &timeout) > 0;
        }

        int readByte() {
            unsigned char c;
            if (read(STDIN_FILENO, &c, 1) == 1) return c;
            return -1;
        }
    }

    TerminalInputHandler::TerminalInputHandler() {
        tcgetattr(STDIN_FILENO, &originalTermios_);

        termios raw = originalTermios_;
        raw.c_lflag &= ~(ICANON | ECHO); // no line buffering, no local echo
        tcsetattr(STDIN_FILENO, TCSANOW, &raw);

        int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
        fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
    }

    TerminalInputHandler::~TerminalInputHandler() {
        tcsetattr(STDIN_FILENO, TCSANOW, &originalTermios_);
    }

    Action TerminalInputHandler::pollAction() {
        if (!byteAvailable()) return Action::None;

        int ch = readByte();
        if (ch < 0) return Action::None;

        if (ch == 27) { // Esc, or the start of an arrow-key escape sequence
            // Give the rest of the sequence a brief chance to arrive. A lone
            // Esc keypress won't have a follow-up byte queued, so this still
            // resolves quickly to Action::Quit if nothing else shows up.
            if (!byteAvailable()) return Action::Quit;

            int second = readByte();
            if (second != '[') return Action::Quit;

            if (!byteAvailable()) return Action::None;
            int third = readByte();

            switch (third) {
                case 'A': return Action::RotateCW;   // Up
                case 'B': return Action::SoftDrop;   // Down
                case 'C': return Action::MoveRight;  // Right
                case 'D': return Action::MoveLeft;   // Left
                default:  return Action::None;
            }
        }

        switch (ch) {
            case 'a': case 'A': return Action::MoveLeft;
            case 'd': case 'D': return Action::MoveRight;
            case 's': case 'S': return Action::SoftDrop;
            case 'w': case 'W': return Action::RotateCW;
            case 'e': case 'E': return Action::RotateCW;
            case 'q': case 'Q': return Action::RotateCCW;
            case ' ':           return Action::HardDrop;
            default:            return Action::None;
        }
    }

#endif
