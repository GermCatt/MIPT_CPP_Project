#include "Containers/Container.hpp"
#include "Application/Registration.hpp"
#include "Application/MatchmakingManager.hpp"
#include "Application/GameSession.hpp"

int main() {
  Container container;
  RegisterComponents(container);

  MatchmakingManager matchmaking;
  GameSession session(container);

  MatchRequest request(UserId(0), MatchPreference::Bot);

  auto match = matchmaking.SubmitRequest(request);
  auto result = session.Play(match);
}