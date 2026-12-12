//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_MATCHMACKINGMANAGER_HPP
#define MIPT_CPP_PROJECT1_MATCHMACKINGMANAGER_HPP

#include "MatchRequests.hpp"
#include "Match.hpp"

class MatchmakingManager final {
public:
  Match SubmitRequest(const MatchRequest& request);
};

#endif // MIPT_CPP_PROJECT1_MATCHMACKINGMANAGER_HPP
