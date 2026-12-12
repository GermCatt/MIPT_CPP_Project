#include "ShotInputDarhan.hpp"

#include <utility>
#include "Console/ConsoleRadar.hpp"
#include "Console/ConsoleRenderer.hpp"
#include "Console/ConsoleTerminal.hpp"

ConsoleInput::ConsoleInput(std::shared_ptr<const ConsoleStatus> status)
    : status_(std::move(status)) {}

Position ConsoleInput::GetShot(const PlayerView& view) {
    const auto& radar = view.GetRadar();
    bool repeated = false;
    while (true) {
        std::string text = status_->Text() + "  Your turn   (" +
            std::to_string(cursor_.x) + ", " + std::to_string(cursor_.y) + ")";
        text += repeated ? "   Already shot. Choose another cell."
                         : "   Arrows move   Enter shoot   Q back";
        ConsoleRenderer::DrawGame(view, cursor_, text);

        const auto key = ConsoleTerminal::ReadKey();
        if (ConsoleTerminal::MoveCursor(cursor_, key)) {
            repeated = false;
        } else if (key == ConsoleTerminal::Key::Enter) {
            if (ConsoleRadar::GetCell(radar, cursor_.x, cursor_.y) == BoardInput::Cell::Unknown)
                return cursor_;
            repeated = true;
        }
    }
}
