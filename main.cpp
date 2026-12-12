#include "Containers/Container.hpp"
#include "Application/Registration.hpp"
#include "Application/MatchmakingManager.hpp"
#include "Application/GameSession.hpp"
#include "Application/ConsoleUI.hpp"

int main() {
  Container container;
  RegisterComponents(container);

  MatchmakingManager matchmaking;
  GameSession session(container);

  ConsoleUI ui(matchmaking, session);
  ui.Run();
}