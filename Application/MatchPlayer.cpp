//
// Created by Леонид Наумов on 12.12.2026.
//

#include "MatchPlayer.hpp"

MatchPlayer::MatchPlayer(UserId user_id, ControlType control_type, AlgorithmId algorithm_id)
    : user_id_(user_id),
      control_type_(control_type),
      algorithm_id_(std::move(algorithm_id)) {}

UserId MatchPlayer::GetUserId() const {
  return user_id_;
}

ControlType MatchPlayer::GetControlType() const {
  return control_type_;
}

const AlgorithmId& MatchPlayer::GetAlgorithmId() const {
  return algorithm_id_;
}
