#include "ConsoleRenderer.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>

#include "ConsoleTerminal.hpp"
#include "ConsoleRadar.hpp"
#include "common/Config.hpp"

namespace {
struct Cell {
    const char* symbol;
    const char* color;
};

constexpr Cell water{".", "\033[90m"};
constexpr Cell miss{"o", "\033[37m"};
constexpr Cell hit{"X", "\033[1;31m"};
constexpr Cell sunk{"У", "\033[1;35m"};

Cell OwnCell(CellType cell) {
    switch (cell) {
        case CellType::Empty: return water;
        case CellType::Ship1: return {"1", "\033[36m"};
        case CellType::Ship2: return {"2", "\033[36m"};
        case CellType::Ship3: return {"3", "\033[36m"};
        case CellType::Ship4: return {"4", "\033[36m"};
        case CellType::Miss: return miss;
        case CellType::Hit: return hit;
        case CellType::Kill: return sunk;
    }
    return water;
}

Cell RadarCell(BoardInput::Cell cell) {
    switch (cell) {
        case BoardInput::Cell::Unknown: return water;
        case BoardInput::Cell::Miss: return miss;
        case BoardInput::Cell::Hit: return hit;
        case BoardInput::Cell::Kill: return sunk;
    }
    return water;
}

void PrintCell(std::ostream& out, Cell cell, bool color, bool selected) {
    if (color) out << (selected ? "\033[30;43;1m" : cell.color);
    out << (selected ? '[' : ' ') << cell.symbol << (selected ? ']' : ' ');
    if (color) out << "\033[0m";
}

void PrintColumns(std::ostream& out) {
    out << "     ";
    for (int x = 0; x < Config::board_size; ++x) out << ' ' << x << ' ';
}

void PrintTitle(std::ostream& out, const char* title, bool color) {
    if (color) out << "\033[2J\033[H\033[1;36m";
    out << "  SEA BATTLE    /    " << title;
    if (color) out << "\033[0m";
    out << "\n\n";
}

bool IsPreviewCell(int x, int y, Position cursor, int length, bool horizontal) {
    if (horizontal) return y == cursor.y && x >= cursor.x && x < cursor.x + length;
    return x == cursor.x && y >= cursor.y && y < cursor.y + length;
}
}

void ConsoleRenderer::DrawGame(
    const PlayerView& view, const std::optional<Position>& cursor,
    const std::string& status, const BoardInput* incoming
) {
    const bool color = ConsoleTerminal::EnableAnsi();
    std::ostringstream out;
    PrintTitle(out, "BATTLE", color);
    out << "              YOUR FIELD                            OPPONENT RADAR\n";
    PrintColumns(out);
    out << "     ";
    PrintColumns(out);
    out << '\n';

    for (int y = 0; y < Config::board_size; ++y) {
        out << std::setw(2) << y << "  |";
        for (int x = 0; x < Config::board_size; ++x) {
            Cell cell = OwnCell(view.GetOwn().GetCell({x, y}));
            // Во время хода бота его радар показывает новые отметки на нашем поле.
            if (incoming && incoming->GetCell(x, y) != BoardInput::Cell::Unknown)
                cell = RadarCell(incoming->GetCell(x, y));
            PrintCell(out, cell, color, false);
        }
        out << "     " << std::setw(2) << y << "  |";
        for (int x = 0; x < Config::board_size; ++x) {
            const bool selected = cursor && cursor->x == x && cursor->y == y;
            PrintCell(out, RadarCell(ConsoleRadar::GetCell(view.GetRadar(), x, y)), color, selected);
        }
        out << '\n';
    }

    out << "\n  1-4 ship    o miss    X hit    У sunk    . water / unknown\n\n";
    std::cout << out.str() << status << '\n' << std::flush;
}

void ConsoleRenderer::DrawPlacement(
    const Field& field, Position cursor, int ship_length, ShipDirection direction,
    bool preview_valid, const std::string& status
) {
    const bool color = ConsoleTerminal::EnableAnsi();
    std::ostringstream out;
    PrintTitle(out, "SHIP PLACEMENT", color);
    PrintColumns(out);
    out << '\n';
    const Position start = direction.Start(cursor, ship_length);
    for (int y = 0; y < Config::board_size; ++y) {
        out << std::setw(2) << y << "  |";
        for (int x = 0; x < Config::board_size; ++x) {
            Cell cell = OwnCell(field[y][x]);
            if (field[y][x] == CellType::Empty &&
                IsPreviewCell(x, y, start, ship_length, direction.Horizontal())) {
                cell = preview_valid ? Cell{"+", "\033[1;32m"} : Cell{"!", "\033[1;31m"};
            }
            PrintCell(out, cell, color, x == cursor.x && y == cursor.y);
        }
        out << '\n';
    }

    if (ship_length > 0) {
        out << "\n  Length " << ship_length << "   " << direction.name
            << (preview_valid ? "   + can place" : "   ! cannot place") << '\n';
    } else {
        out << "\n  All ships placed. Use X to remove a ship before moving it.\n";
    }
    std::cout << out.str() << status << '\n' << std::flush;
}

void ConsoleRenderer::DrawMessage(const std::string& message) {
    PrintTitle(std::cout, "RESULT", ConsoleTerminal::EnableAnsi());
    std::cout << message << '\n' << std::flush;
}
