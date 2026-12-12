#ifndef MIPT_CPP_PROJECT_CONSOLE_RENDERER_HPP
#define MIPT_CPP_PROJECT_CONSOLE_RENDERER_HPP

#include <optional>
#include <string>
#include "ConsoleTerminal.hpp"
#include "common/Field.hpp"
#include "common/game_types.hpp"
#include "common/player_view.hpp"

class ConsoleRenderer {
public:
    static void DrawGame(
        const PlayerView& view,
        const std::optional<Position>& cursor,
        const std::string& status
    );

    static void DrawPlacement(
        const Field& field,
        Position cursor,
        int ship_length,
        bool horizontal,
        bool preview_valid,
        const std::string& status
    );

    static void DrawMessage(const std::string& message);
};

#endif // MIPT_CPP_PROJECT_CONSOLE_RENDERER_HPP
