//
// Created by Леонид Наумов on 12.12.2026.
//
#include "GameResult.hpp"
#include <utility>

GameResult::GameResult(PlayerId winner, GameRecord record)
    : winner_(winner),
      record_(std::move(record)) {}

PlayerId GameResult::GetWinner() const {
  return winner_;
}

const GameRecord& GameResult::GetRecord() const {
  return record_;
}