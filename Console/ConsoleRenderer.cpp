#include "ConsoleRenderer.hpp"

#include <iomanip>
#include <iostream>
#include <string>

#include "ConsoleTerminal.hpp"
#include "Game/board_input.hpp"
#include "common/CellType.hpp"
#include "common/Config.hpp"

namespace {
std::string Paint(const std::string& value, const char* color, bool use_color) {
    if (!use_color) return value;
    return std::string(color) + value + "\033[0m";
}

std::string OwnCell(CellType cell) {
    switch (cell) {
        case CellType::Empty: return ".";
        case CellType::Ship1: return "1";
        case CellType::Ship2: return "2";
        case CellType::Ship3: return "3";
        case CellType::Ship4: return "4";
        case CellType::Miss: return "o";
        case CellType::Hit: return "X";
        case CellType::Kill: return "K";
    }
    return "?";
}

const char* OwnCellColor(CellType cell) {
    switch (cell) {
        case CellType::Empty: return "\033[90m";
        case CellType::Ship1:
        case CellType::Ship2:
        case CellType::Ship3:
        case CellType::Ship4: return "\033[36m";
        case CellType::Miss: return "\033[37m";
        case CellType::Hit: return "\033[31;1m";
        case CellType::Kill: return "\033[35;1m";
    }
    return "\033[37m";
}

std::string RadarCell(BoardInput::Cell cell) {
    switch (cell) {
        case BoardInput::Cell::Unknown: return ".";
        case BoardInput::Cell::Miss: return "o";
        case BoardInput::Cell::Hit: return "X";
        case BoardInput::Cell::Kill: return "K";
    }
    return "?";
}

const char* RadarCellColor(BoardInput::Cell cell) {
    switch (cell) {
        case BoardInput::Cell::Unknown: return "\033[90m";
        case BoardInput::Cell::Miss: return "\033[37m";
        case BoardInput::Cell::Hit: return "\033[31;1m";
        case BoardInput::Cell::Kill: return "\033[35;1m";
    }
    return "\033[37m";
}

void PrintCell(const std::string& value, const char* color,
               bool use_color, bool selected) {
    std::string cell = " " + value + " ";
    if (selected) {
        std::cout << Paint(cell, "\033[30;43;1m", use_color);
    } else {
        std::cout << Paint(cell, color, use_color);
    }
}

void PrintBoardTitles(bool use_color) {
    std::cout << Paint("             YOUR FIELD", "\033[1;36m", use_color)
              << "                 "
              << Paint("OPPONENT RADAR", "\033[1;36m", use_color)
              << '\n';
}

void PrintColumnNumbers() {
    std::cout << "     ";
    for (int x = 0; x < Config::board_size; ++x) {
        std::cout << ' ' << std::setw(1) << x << ' ';
    }
    std::cout << "          ";
    for (int x = 0; x < Config::board_size; ++x) {
        std::cout << ' ' << std::setw(1) << x << ' ';
    }
    std::cout << '\n';
}

bool IsPreviewCell(int x, int y, Position cursor, int length, bool horizontal) {
    for (int i = 0; i < length; ++i) {
        const int preview_x = cursor.x + (horizontal ? i : 0);
        const int preview_y = cursor.y + (horizontal ? 0 : i);
        if (x == preview_x && y == preview_y) return true;
    }
    return false;
}
}

void ConsoleRenderer::DrawGame(
    const PlayerView& view,
    const std::optional<Position>& cursor,
    const std::string& status
) {
    const bool use_color = ConsoleTerminal::EnableAnsi();
    ConsoleTerminal::ClearScreen();

    std::cout << Paint("=========================== SEA BATTLE ===========================",
                       "\033[1;34m", use_color) << "\n\n";
    PrintBoardTitles(use_color);
    PrintColumnNumbers();

    for (int y = 0; y < Config::board_size; ++y) {
        std::cout << std::setw(2) << y << "  |";
        for (int x = 0; x < Config::board_size; ++x) {
            const CellType cell = view.GetOwn().GetCell({x, y});
            PrintCell(OwnCell(cell), OwnCellColor(cell), use_color, false);
        }

        std::cout << "       " << std::setw(2) << y << "  |";
        for (int x = 0; x < Config::board_size; ++x) {
            const BoardInput::Cell cell = view.GetRadar().GetCell(x, y);
            const bool selected = cursor.has_value() &&
                                  cursor->x == x && cursor->y == y;
            PrintCell(RadarCell(cell), RadarCellColor(cell), use_color, selected);
        }
        std::cout << '\n';
    }

    std::cout << "\nLegend: ship = 1-4, miss = o, hit = X, sunk = K, unknown = .\n";
    std::cout << status << '\n' << std::flush;
}

void ConsoleRenderer::DrawPlacement(
    const Field& field,
    Position cursor,
    int ship_length,
    bool horizontal,
    bool preview_valid,
    const std::string& status
) {
    const bool use_color = ConsoleTerminal::EnableAnsi();
    ConsoleTerminal::ClearScreen();

    std::cout << Paint("===================== SHIP PLACEMENT =====================",
                       "\033[1;34m", use_color) << "\n\n";
    std::cout << "     ";
    for (int x = 0; x < Config::board_size; ++x) {
        std::cout << ' ' << x << ' ';
    }
    std::cout << '\n';

    for (int y = 0; y < Config::board_size; ++y) {
        std::cout << std::setw(2) << y << "  |";
        for (int x = 0; x < Config::board_size; ++x) {
            const CellType cell = field[y][x];
            std::string value = OwnCell(cell);
            const bool preview = IsPreviewCell(x, y, cursor, ship_length, horizontal);
            const bool selected = x == cursor.x && y == cursor.y;
            const char* color = OwnCellColor(cell);

            if (preview && cell == CellType::Empty) {
                value = preview_valid ? "+" : "!";
                color = preview_valid ? "\033[32;1m" : "\033[31;1m";
            }
            PrintCell(value, color, use_color, selected);
        }
        std::cout << '\n';
    }

    std::cout << "\nShips: 1 - single, 2 - double, 3 - triple, 4 - four-deck\n";
    std::cout << "Preview: " << (horizontal ? "horizontal" : "vertical")
              << ", length " << ship_length
              << (preview_valid ? " (can place)" : " (cannot place)") << '\n';
    std::cout << status << '\n' << std::flush;
}

void ConsoleRenderer::DrawMessage(const std::string& message) {
    const bool use_color = ConsoleTerminal::EnableAnsi();
    ConsoleTerminal::ClearScreen();
    std::cout << Paint("=========================== SEA BATTLE ===========================",
                       "\033[1;34m", use_color) << "\n\n";
    std::cout << message << '\n' << std::flush;
}
