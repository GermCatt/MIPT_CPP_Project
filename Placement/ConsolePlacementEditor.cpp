#include "ConsolePlacementEditor.hpp"

#include <array>
#include <sstream>
#include "Console/ConsoleRenderer.hpp"
#include "Console/ConsoleTerminal.hpp"
#include "Placement/RandomPlacementProvider.hpp"
#include "PlacementTools/PlacementDraft.hpp"
#include "common/Config.hpp"

namespace {
constexpr std::array<ShipDirection, 4> directions{{
    {1, 0, "right"}, {0, 1, "down"}, {-1, 0, "left"}, {0, -1, "up"}
}};

// Импортируем готовые корабли через PlacementDraft, чтобы их можно было править.
void Randomize(PlacementDraft& draft) {
    const auto field = RandomPlacementProvider().CreatePlacement();
    draft.ClearField();
    for (int y = 0; y < Config::board_size; ++y) {
        for (int x = 0; x < Config::board_size; ++x) {
            const CellType ship = (*field)[y][x];
            if (ship == CellType::Empty || draft.GetField()[y][x] != CellType::Empty)
                continue;
            const bool horizontal = x + 1 < Config::board_size && (*field)[y][x + 1] == ship;
            draft.PlaceShip({x, y}, static_cast<int>(ship), horizontal);
        }
    }
}

std::string Status(const PlacementDraft& draft, const std::string& message, bool ready) {
    std::ostringstream out;
    out << "  Ships left   ";
    for (int length = 1; length <= 4; ++length) {
        const int left = draft.GetRemainingShips(length);
        out << length << "-deck " << left << "    ";
    }
    out << "\n\n  Arrows move   1-4 size   R rotate   Space place   X remove"
        << "\n  A random      C clear    Enter start battle      Q back\n\n  ";
    if (!message.empty()) out << message;
    else if (ready) out << "Fleet ready! Press Enter to start.";
    else out << "Leave at least one free cell between ships, even diagonally.";
    return out.str();
}
}

std::unique_ptr<Field> ConsolePlacementEditor::CreatePlacement() {
    using ConsoleTerminal::Key;
    PlacementDraft draft;
    Position cursor{0, 0};
    int length = 4;
    std::size_t rotation = 0;
    std::string message;
    bool ready = false;

    while (true) {
        const ShipDirection direction = directions[rotation];
        const Position start = direction.Start(cursor, length);
        const bool horizontal = direction.Horizontal();
        ConsoleRenderer::DrawPlacement(draft.GetField(), cursor, ready ? 0 : length, direction,
            draft.CanPlaceShip(start, length, horizontal), Status(draft, message, ready));

        const Key key = ConsoleTerminal::ReadKey();
        message.clear();
        if (ConsoleTerminal::MoveCursor(cursor, key)) continue;

        switch (key) {
            case Key::One: length = 1; break;
            case Key::Two: length = 2; break;
            case Key::Three: length = 3; break;
            case Key::Four: length = 4; break;
            case Key::Rotate: rotation = (rotation + 1) % directions.size(); break;
            case Key::Place:
                if (draft.PlaceShip(start, length, horizontal)) {
                    ready = draft.IsComplete();
                } else {
                    message = "Cannot place here. Check the ship count, border and spacing.";
                }
                break;
            case Key::Remove:
                if (draft.RemoveShip(cursor)) ready = false;
                else message = "No ship here.";
                break;
            case Key::Clear: draft.ClearField(); ready = false; break;
            case Key::Random: Randomize(draft); ready = draft.IsComplete(); break;
            case Key::Enter:
                if (draft.IsComplete()) return std::make_unique<Field>(draft.GetField());
                message = "Fleet incomplete. Place all ships or press A for a random fleet.";
                break;
            default: break;
        }
    }
}
