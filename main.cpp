#include "Containers/Container.hpp"
#include "Application/Registration.hpp"
#include "Application/MatchmakingManager.hpp"
#include "Application/GameSession.hpp"
#include "Application/ConsoleUI.hpp"
#include "Application/Authorization.hpp"

int main() {
  Container container;
  RegisterComponents(container);
  auto users = container.Create<IUserRepository>();
  auto statistics = container.Create<IStatisticsStorage>();
  Authorization authorization(*users, *statistics);
  MatchmakingManager matchmaking;
  GameSession session(container);
  ConsoleUI ui(matchmaking,session,authorization,*statistics);
  ui.Run();
}