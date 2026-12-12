#include "Containers/Container.hpp"
#include "Application/Registration.hpp"
#include "Application/MatchmakingManager.hpp"
#include "Application/GameSession.hpp"
#include "Application/Authorization.hpp"
#include "Application/TerminalUI.hpp"
#include "Algorithms/AlgorithmRegistry.hpp"
#include "Game/Game.hpp"

#include <string_view>

int main(int argc, char* argv[]) {
  Container container;
  RegisterComponents(container);

  auto algorithms = container.Create<AlgorithmRegistry>();
  RegisterAlgorithms(container, *algorithms);

  // Direct game testing
  if (argc > 1 && std::string_view(argv[1]) == "--test-game") {
    Game game(
        container.Create<IGameField>(),
        container.Create<IGameOutput>(),
        container.Create<IShotInput>("human"),
        container.Create<IShotInput>("hard")
    );

    game.Run();
    return 0;
  }

  auto users = container.Create<IUserRepository>();
  auto statistics = container.Create<IStatisticsStorage>();

  Authorization authorization(*users, *statistics);
  MatchmakingManager matchmaking;
  GameSession session(container, *statistics);

  TerminalUI ui(
      matchmaking,
      session,
      authorization,
      *statistics,
      *algorithms
  );

  ui.Run();

  return 0;
}