#include "OutputDarhan.hpp"

#include <chrono>
#include <thread>
#include <utility>
#include "Console/ConsoleRenderer.hpp"
#include "Console/ConsoleTerminal.hpp"

namespace {
const char* ResultName(ShotResult result) {
    switch (result) {
        case ShotResult::hit: return "Hit";
        case ShotResult::kill: return "Sunk";
        case ShotResult::miss: return "Miss";
        case ShotResult::AlreadyShot: return "Already shot";
    }
    return "?";
}
}

ConsoleOutput::ConsoleOutput(std::shared_ptr<ConsoleStatus> status)
    : status_(std::move(status)) {
    *status_ = {};
}

void ConsoleOutput::Draw(const std::string& message) const {
    const std::string text = status_->Text() + "  " + message;
    if (human_view_) {
        ConsoleRenderer::DrawGame(*human_view_, std::nullopt, text,
                                  incoming_ ? &*incoming_ : nullptr);
    } else {
        ConsoleRenderer::DrawMessage(text);
    }
}

void ConsoleOutput::ShowTurn(PlayerId player) {
    turn_ = player == PlayerId::first ? "Your turn" : "Bot turn";
    shot_made_ = false;
}

void ConsoleOutput::SetPlayerView(PlayerId player, const PlayerView& view) {
    if (player == PlayerId::first) {
        human_view_ = view;
        incoming_.reset();
        // Перед выстрелом ConsoleInput сам нарисует поле с курсором.
        if (!shot_made_) return;
    } else {
        // Поле бота скрыто. Его радар содержит лишь выстрелы по нашему полю.
        incoming_ = view.GetRadar();
    }
    Draw(turn_);
    if (player == PlayerId::second && shot_made_ && ConsoleTerminal::IsInteractive())
        std::this_thread::sleep_for(std::chrono::milliseconds(450));
}

void ConsoleOutput::ShowShotResult(PlayerId player, Position pos, ShotResult result) {
    const bool human = player == PlayerId::first;
    auto& line = human ? status_->human : status_->bot;
    line = std::string(human ? "You" : "Bot") + " shot (" + std::to_string(pos.x)
         + ", " + std::to_string(pos.y) + ")  " + ResultName(result);
    // Game передаст обновлённое поле следующим вызовом SetPlayerView.
    shot_made_ = true;
}

void ConsoleOutput::FinalScreen(PlayerId winner) {
    Draw(winner == PlayerId::first ? "Victory! You won!" : "Defeat. Bot won!");
}
