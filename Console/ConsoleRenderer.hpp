#ifndef MIPT_CPP_PROJECT_CONSOLE_RENDERER_HPP
#define MIPT_CPP_PROJECT_CONSOLE_RENDERER_HPP

#include <optional>
#include <string>
#include "common/Field.hpp"
#include "common/game_types.hpp"
#include "common/player_view.hpp"

struct ShipDirection {
    int dx;
    int dy;
    const char* name;

    // PlacementDraft строит корабль от левой или верхней палубы.
    Position Start(Position cursor, int length) const {
        if (dx < 0) cursor.x -= length - 1;
        if (dy < 0) cursor.y -= length - 1;
        return cursor;
    }

    bool Horizontal() const { return dy == 0; }
};

class ConsoleRenderer {
public:
    static void DrawGame(
        const PlayerView& view,
        const std::optional<Position>& cursor,
        const std::string& status,
        const BoardInput* incoming = nullptr
    );

    static void DrawPlacement(
        const Field& field,
        Position cursor,
        int ship_length,
        ShipDirection direction,
        bool preview_valid,
        const std::string& status
    );

    static void DrawMessage(const std::string& message);
};

#endif // MIPT_CPP_PROJECT_CONSOLE_RENDERER_HPP
