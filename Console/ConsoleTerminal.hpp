#pragma once

#include <exception>
#include "common/game_types.hpp"

namespace ConsoleTerminal {
enum class Key {
    Up, Down, Left, Right, Enter, Place, Remove, Rotate, Clear, Random,
    One, Two, Three, Four, Other
};

struct Cancelled : std::exception {
    const char* what() const noexcept override { return "Game cancelled"; }
};

Key ReadKey();
bool MoveCursor(Position& cursor, Key key);
bool EnableAnsi();
bool IsInteractive();
}
