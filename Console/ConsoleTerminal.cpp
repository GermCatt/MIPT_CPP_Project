#include "ConsoleTerminal.hpp"

#include <cstdio>
#include <cstdlib>
#include <stdexcept>
#include <string_view>
#include "common/Config.hpp"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <conio.h>
#include <io.h>
#else
#include <cerrno>
#include <poll.h>
#include <termios.h>
#include <unistd.h>
#endif

namespace ConsoleTerminal {
bool IsInteractive() {
#ifdef _WIN32
    return _isatty(_fileno(stdin)) && _isatty(_fileno(stdout));
#else
    return isatty(STDIN_FILENO) && isatty(STDOUT_FILENO);
#endif
}

bool EnableAnsi() {
#ifdef _WIN32
    // Для кириллических обозначений используем UTF-8 и возвращаем
    // исходную кодировку консоли при выходе из приложения.
    struct OutputEncoding {
        UINT original = GetConsoleOutputCP();
        ~OutputEncoding() {
            if (original != 0 && original != CP_UTF8) SetConsoleOutputCP(original);
        }
    };
    static const OutputEncoding encoding{};
    if (encoding.original && GetConsoleOutputCP() != CP_UTF8) SetConsoleOutputCP(CP_UTF8);
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode{};
    return GetConsoleMode(output, &mode) &&
           SetConsoleMode(output, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#else
    const char* term = std::getenv("TERM");
    return isatty(STDOUT_FILENO) && (!term || std::string_view(term) != "dumb");
#endif
}

namespace {
#ifndef _WIN32
// Восстанавливаем настройки перед возвратом в меню и при исключениях.
class KeyMode {
    termios saved_{};
    bool active_ = isatty(STDIN_FILENO);
public:
    KeyMode() {
        if (!active_) return;
        if (tcgetattr(STDIN_FILENO, &saved_) != 0)
            throw std::runtime_error("Cannot read terminal settings");
        termios mode = saved_;
        mode.c_lflag &= ~(ICANON | ECHO | ISIG);
        mode.c_cc[VMIN] = 1;
        mode.c_cc[VTIME] = 0;
        if (tcsetattr(STDIN_FILENO, TCSANOW, &mode) != 0)
            throw std::runtime_error("Cannot set terminal mode");
    }
    ~KeyMode() {
        if (active_) tcsetattr(STDIN_FILENO, TCSANOW, &saved_);
    }
};

int ReadByte(int timeout = -1) {
    pollfd input{STDIN_FILENO, POLLIN, 0};
    int ready;
    do {
        ready = poll(&input, 1, timeout);
    } while (ready < 0 && errno == EINTR);
    if (ready == 0) return EOF;
    unsigned char ch;
    if (ready < 0 || read(STDIN_FILENO, &ch, 1) != 1) throw Cancelled{};
    return ch;
}
#endif
}

Key ReadKey() {
#ifdef _WIN32
    const bool console = _isatty(_fileno(stdin));
    const int ch = console ? _getch() : std::getchar();
    if (console && (ch == 0 || ch == 224)) {
        switch (_getch()) {
            case 72: return Key::Up;
            case 80: return Key::Down;
            case 75: return Key::Left;
            case 77: return Key::Right;
            case 83: return Key::Remove;
            default: return Key::Other;
        }
    }
#else
    KeyMode mode;
    const int ch = ReadByte();
    if (ch == 27) {
        int prefix = ReadByte(100);
        if (prefix != '[' && prefix != 'O') return Key::Other;
        switch (ReadByte(100)) {
            case 'A': return Key::Up;
            case 'B': return Key::Down;
            case 'C': return Key::Right;
            case 'D': return Key::Left;
            case '3': return ReadByte(100) == '~' ? Key::Remove : Key::Other;
            default: return Key::Other;
        }
    }
#endif
    switch (ch) {
        case '\n': case '\r': return Key::Enter;
        case ' ': return Key::Place;
        case '1': return Key::One;
        case '2': return Key::Two;
        case '3': return Key::Three;
        case '4': return Key::Four;
        case 'r': case 'R': return Key::Rotate;
        case 'x': case 'X': case 8: case 127: return Key::Remove;
        case 'c': case 'C': return Key::Clear;
        case 'a': case 'A': return Key::Random;
        case 'q': case 'Q': case 3: case 4: case EOF: throw Cancelled{};
        default: return Key::Other;
    }
}

bool MoveCursor(Position& cursor, Key key) {
    constexpr int last = Config::board_size - 1;
    switch (key) {
        case Key::Up:    if (cursor.y > 0) --cursor.y; break;
        case Key::Down:  if (cursor.y < last) ++cursor.y; break;
        case Key::Left:  if (cursor.x > 0) --cursor.x; break;
        case Key::Right: if (cursor.x < last) ++cursor.x; break;
        default: return false;
    }
    return true;
}
}
