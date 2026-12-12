//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_MATCHPLAYER_HPP
#define MIPT_CPP_PROJECT1_MATCHPLAYER_HPP

#include "common/UserId.hpp"
#include "common/MatchPreference.hpp"
#include "common/AlgorithmId.hpp"

class MatchPlayer final {
private:
  UserId user_id_;
  ControlType control_type_;
  AlgorithmId algorithm_id_;

public:
  MatchPlayer(UserId user_id, ControlType control_type, AlgorithmId algorithm_id);
  UserId GetUserId() const;
  ControlType GetControlType() const;
  const AlgorithmId& GetAlgorithmId() const;
};

#endif // MIPT_CPP_PROJECT1_MATCHPLAYER_HPP
