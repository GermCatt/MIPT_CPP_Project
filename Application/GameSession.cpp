#include "GameSession.hpp"
#include "Game/Game.hpp"
#include "Interfaces/IGameField.hpp"
#include "Interfaces/IGameOutput.hpp"
#include "common/errors.hpp"

GameSession::GameSession(Container& container, IStatisticsStorage& statistics)
    : container_(container), statistics_(statistics) {}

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
  Game game(container_.Create<IGameField>(),
      container_.Create<IGameOutput>(),
      CreateInput(match.GetFirst().GetControlType()),
      CreateInput(match.GetSecond().GetControlType())
  );
  auto result = game.Run();
  UpdatePlayerStatistics(match.GetFirst(),result.GetWinner() == PlayerId::first);
  UpdatePlayerStatistics(match.GetSecond(),result.GetWinner() == PlayerId::second);
  return result;
}

void GameSession::UpdatePlayerStatistics(const MatchPlayer& player, bool won) {
  UserId id = player.GetUserId();
  if (id.IsGuest()) {
    return;
  }
  statistics_.RecordResult(id, won);
}