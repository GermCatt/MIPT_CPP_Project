//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_MATCH_HPP
#define MIPT_CPP_PROJECT1_MATCH_HPP

#include "MatchPlayer.hpp"

class Match final {
private:
  MatchPlayer first_;
  MatchPlayer second_;

public:
  Match(MatchPlayer first, MatchPlayer second);

  const MatchPlayer& GetFirst() const;
  const MatchPlayer& GetSecond() const;
};

#endif // MIPT_CPP_PROJECT1_MATCH_HPP
