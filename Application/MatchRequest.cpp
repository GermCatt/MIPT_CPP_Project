
#include "MatchRequest.hpp"

MatchRequest::MatchRequest(UserId user_id, MatchPreference preference, AlgorithmId algorithm_id)
    : user_id_(user_id), preference_(preference), algorithm_id_(std::move(algorithm_id)) {}

UserId MatchRequest::GetUserId() const {
  return user_id_;
}

MatchPreference MatchRequest::GetPreference() const {
  return preference_;
}

const AlgorithmId& MatchRequest::GetAlgorithmId() const {
  return algorithm_id_;
}