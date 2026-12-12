
#ifndef CPP_PROJECT_ISHOTINPUT_HPP
#define CPP_PROJECT_ISHOTINPUT_HPP

#include <iostream>

#ifdef _WIN32
    #include <conio.h>
#elif defined(__linux__) || defined(__APPLE__)
    #include <termios.h>
    #include <unistd.h>
    #include <sys/select.h>
    #include <sys/time.h>
#else
    #error Unsupported operating system
#endif

#include "common/game_types.hpp"
#include "common/player_view.hpp"
#include "Interfaces/IShotInput.hpp"
#include "common/Config.hpp"

enum class ClipBoardKey {
    Up,
    Down,
    Left,
    Right,
    Enter,
    Other
};

namespace ClipBoardInput {

#ifdef _WIN32

inline ClipBoardKey ReadKey() {
    int key = _getch();

    if (key == 13) {
        return ClipBoardKey::Enter;
    }

    if (key == 0 || key == 224) {
        key = _getch();

        switch (key) {
            case 72: return ClipBoardKey::Up;
            case 80: return ClipBoardKey::Down;
            case 75: return ClipBoardKey::Left;
            case 77: return ClipBoardKey::Right;
        }
    }

    return ClipBoardKey::Other;
}

#elif defined(__linux__) || defined(__APPLE__)

inline bool ReadByte(char& c, int timeout_ms) {
    fd_set set;
    FD_ZERO(&set);
    FD_SET(STDIN_FILENO, &set);

    timeval timeout{};
    timeout.tv_usec = timeout_ms * 1000;

    int result = select(STDIN_FILENO + 1, &set, nullptr, nullptr, &timeout);

    return result > 0 && read(STDIN_FILENO, &c, 1) == 1;
}

inline ClipBoardKey ReadKey() {
    termios old_settings{};

    if (tcgetattr(STDIN_FILENO, &old_settings) == -1) {
        return ClipBoardKey::Other;
    }

    termios new_settings = old_settings;
    new_settings.c_lflag &= ~(ICANON | ECHO);
    new_settings.c_cc[VMIN] = 1;
    new_settings.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSANOW, &new_settings) == -1) {
        return ClipBoardKey::Other;
    }

    char c;
    ClipBoardKey result = ClipBoardKey::Other;

    if (read(STDIN_FILENO, &c, 1) == 1) {
        if (c == '\n' || c == '\r') {
            result = ClipBoardKey::Enter;
        }
        else if (c == 27) {
            char first;
            char second;

            if (ReadByte(first, 100) &&
                (first == '[' || first == 'O') &&
                ReadByte(second, 100)) {

                switch (second) {
                    case 'A': result = ClipBoardKey::Up; break;
                    case 'B': result = ClipBoardKey::Down; break;
                    case 'C': result = ClipBoardKey::Right; break;
                    case 'D': result = ClipBoardKey::Left; break;
                }
            }
        }
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &old_settings);

    return result;
}

#endif

}

class IShotInputDarhan : public IShotInput {
public:
    virtual ~IShotInputDarhan() = default;

    Position GetShot(const PlayerView& View) override {
        Position shot = {0, 0};
        BoardInput radar = View.GetRadar();
        ConsoleBoardRenderer renderer;
        while (true) {
            renderer.Draw(View, shot.x, shot.y);
            ClipBoardKey key = ClipBoardInput::ReadKey();

            if (key == ClipBoardKey::Enter) {
                break;
            }

            switch (key) {
                case ClipBoardKey::Up:
                    if (shot.y < Config::BOARD_SIZE) shot.y++;
                    break;

                case ClipBoardKey::Down:
                    if (shot.y > 0) shot.y--;
                    break;

                case ClipBoardKey::Left:
                    if (shot.x < Config::BOARD_SIZE) shot.x++;
                    break;

                case ClipBoardKey::Right:
                    if (shot.x > 0) shot.x--;
                    break;

                default:
                    std::cout << "Use arrows to move the cursor and press Enter to shoot."
                              << std::endl;
                    break;
            }
        }

        return shot;
    }
};

#endif // CPP_PROJECT_ISHOTINPUT_HPP
