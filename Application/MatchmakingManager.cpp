//
// Created by Леонид Наумов on 12.12.2026.
//

#include "MatchmakingManager.hpp"
#include "common/errors.hpp"

Match MatchmakingManager::SubmitRequest(const MatchRequest& request) {
  switch (request.GetPreference()) {
    case MatchPreference::Bot:
      return Match(MatchPlayer(request.GetUserId(), ControlType::Human),
             MatchPlayer(UserId(0), ControlType::Bot));
  }
  throw InvalidArgumentError("Неизвестный режим игры");
}
