//
// Created by Леонид Наумов on 12.12.2026.
//

#include "GameSession.hpp"

#include "Game/Game.hpp"
#include "Game/BoardStage.hpp"
#include "Interfaces/IGameOutput.hpp"
#include "common/errors.hpp"

GameSession::GameSession(Container& container)
    : container_(container) {}

std::unique_ptr<IShotInput> GameSession::CreateInput(ControlType type) {
  switch (type) {
    case ControlType::Human:
      return container_.Create<IShotInput>("human");

    case ControlType::Bot:
      return container_.Create<IShotInput>("bot");
  }
  throw InvalidArgumentError("Неизвестный тип игрока");
}

GameResult GameSession::Play(const Match& match) {
  Game game(container_.Create<BoardStage>(),
      container_.Create<IGameOutput>(),
      CreateInput(match.GetFirst().GetControlType()),
      CreateInput(match.GetSecond().GetControlType())
  );

  return game.Run();
}
