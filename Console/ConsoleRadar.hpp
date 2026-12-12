#pragma once

#include <algorithm>
#include "Game/board_input.hpp"
#include "common/Config.hpp"

namespace ConsoleRadar {
// Одна проверка для отрисовки и ввода. Вокруг потопленного корабля
// по правилам не может быть других кораблей, даже по диагонали.
inline BoardInput::Cell GetCell(const BoardInput& radar, int x, int y) {
    using Cell = BoardInput::Cell;
    const auto cell = radar.GetCell(x, y);
    if (cell != Cell::Unknown) return cell;

    constexpr int last = Config::board_size - 1;
    for (int row = std::max(0, y - 1); row <= std::min(last, y + 1); ++row) {
        for (int col = std::max(0, x - 1); col <= std::min(last, x + 1); ++col) {
            if (radar.GetCell(col, row) == Cell::Kill) return Cell::Miss;
        }
    }
    return Cell::Unknown;
}
}
