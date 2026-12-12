#include "Containers/Container.hpp"
#include "Application/Registration.hpp"
#include "Application/MatchmakingManager.hpp"
#include "Application/GameSession.hpp"
#include "Application/Authorization.hpp"

#include <iostream>

#if __has_include("Application/ConsoleUI.hpp")
#include "Application/ConsoleUI.hpp"
#endif

int main() {
  Container container;
  RegisterComponents(container);

  auto users = container.Create<IUserRepository>();
  auto statistics = container.Create<IStatisticsStorage>();

  Authorization authorization(*users, *statistics);
  MatchmakingManager matchmaking;
  GameSession session(container, *statistics);

#if __has_include("Application/ConsoleUI.hpp")
  ConsoleUI ui(
      matchmaking,
      session,
      authorization,
      *statistics
  );

  ui.Run();
#else
  std::cout << "Application UI is not connected\n";
#endif
}