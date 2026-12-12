//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_MATCHRECOESTS_HPP
#define MIPT_CPP_PROJECT1_MATCHRECOESTS_HPP

#include "common/UserId.hpp"
#include "common/MatchPreference.hpp"
#include "common/AlgorithmId.hpp"

class MatchRequest final {
private:
  UserId user_id_;
  MatchPreference preference_;
  AlgorithmId algorithm_id_;

public:
  MatchRequest(UserId user_id, MatchPreference preference, AlgorithmId algorithm_id);
  UserId GetUserId() const;
  MatchPreference GetPreference() const;
  const AlgorithmId& GetAlgorithmId() const;
};

#endif // MIPT_CPP_PROJECT1_MATCHRECOESTS_HPP
