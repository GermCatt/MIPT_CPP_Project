
#include "MatchRequests.hpp"

MatchRequest::MatchRequest(
    UserId user_id,
    MatchPreference preference
)
    : user_id_(user_id),
      preference_(preference) {}

UserId MatchRequest::GetUserId() const {
  return user_id_;
}

MatchPreference MatchRequest::GetPreference() const {
  return preference_;
}