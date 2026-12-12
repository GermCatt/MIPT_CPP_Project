//
// Created by Леонид Наумов on 22.11.2026.
//

#include "Game.hpp"
#include "Interfaces/IGameOutput.hpp"
#include "Interfaces/IGameField.hpp"
#include "Interfaces/IShotInput.hpp"
#include "common/game_types.hpp"
#include "common/errors.hpp"

Game::Game(
    std::unique_ptr<IGameField> field,
    std::unique_ptr<IGameOutput> output,
    std::unique_ptr<IShotInput> first_input,
    std::unique_ptr<IShotInput> second_input
)
    : field_(std::move(field)),
      output_(std::move(output)),
      first_input_(std::move(first_input)),
      second_input_(std::move(second_input))
{
    if (!field_ || !output_ || !first_input_ || !second_input_) {
        throw InvalidArgumentError(
            "Game: передана пустая зависимость"
        );
    }
}

IShotInput& Game::GetCorrentInput() {
    if (TurnOrder == PlayerId::first) {
        return *first_input_;
    } else {
        return *second_input_;
    }
}

ShotResult Game::PlayerMove() {
    PlayerView view = field_->GetPlayerView(TurnOrder);
    output_->ShowTurn(TurnOrder);
    output_->SetPlayerView(TurnOrder, view);
    Position pos = GetCorrentInput().GetShot(view);
    ShotResult result = field_->GetShotResult(TurnOrder, pos);
    output_->ShowShotResult(TurnOrder, pos, result);
    while (result == ShotResult::AlreadyShot) {
        pos = GetCorrentInput().GetShot(view);
        result = field_->GetShotResult(TurnOrder, pos);
        output_->ShowShotResult(TurnOrder, pos, result);
    }
    PlayerView UpdatePlayerView = field_->GetPlayerView(TurnOrder);
    output_->SetPlayerView(TurnOrder, UpdatePlayerView);
    return result;
}

void Game::ChangeTurn(ShotResult result) {
    if (result == ShotResult::miss) {
        if (TurnOrder == PlayerId::first) {
            TurnOrder = PlayerId::second;
        } else {
            TurnOrder = PlayerId::first;
        }
    }
}


GameResult Game::Run() {
    while (true) {
        ShotResult result = PlayerMove();
        if (field_->IsGameOver(TurnOrder)) {
            break;
        }
        ChangeTurn(result);
    };
    output_->FinalScreen(TurnOrder);
    return GameResult(TurnOrder, GameRecord{});
}