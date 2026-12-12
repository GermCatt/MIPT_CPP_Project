//
// Created by Леонид Наумов on 12.12.2026.
//

#include "MatchPlayer.hpp"

MatchPlayer::MatchPlayer(
    UserId user_id,
    ControlType control_type
)
    : user_id_(user_id),
      control_type_(control_type) {}

UserId MatchPlayer::GetUserId() const {
  return user_id_;
}

ControlType MatchPlayer::GetControlType() const {
  return control_type_;
}
