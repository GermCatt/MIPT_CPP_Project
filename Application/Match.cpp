//
// Created by Леонид Наумов on 12.12.2026.
//

#include "Match.hpp"
#include <utility>

Match::Match(MatchPlayer first, MatchPlayer second)
    : first_(std::move(first)),
      second_(std::move(second)) {}

const MatchPlayer& Match::GetFirst() const {
  return first_;
}

const MatchPlayer& Match::GetSecond() const {
  return second_;
}