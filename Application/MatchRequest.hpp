//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_MATCHRECOESTS_HPP
#define MIPT_CPP_PROJECT1_MATCHRECOESTS_HPP

#include "common/UserId.hpp"
#include "common/MatchPreference.hpp"

class MatchRequest final {
private:
  UserId user_id_;
  MatchPreference preference_;

public:
  MatchRequest(UserId user_id, MatchPreference preference);
  UserId GetUserId() const;
  MatchPreference GetPreference() const;
};

#endif // MIPT_CPP_PROJECT1_MATCHRECOESTS_HPP
