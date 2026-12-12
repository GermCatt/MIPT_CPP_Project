//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_GAMESESSION_HPP
#define MIPT_CPP_PROJECT1_GAMESESSION_HPP

#include <memory>

#include "Match.hpp"
#include "Containers/Container.hpp"
#include "common/GameResult.hpp"
#include "Interfaces/IShotInput.hpp"
#include "Interfaces/IStatisticsStorage.hpp"

class GameSession final {
private:
  Container& container_;
  IStatisticsStorage& statistics_;
  std::unique_ptr<IShotInput> CreateInput(const MatchPlayer& player);
  void UpdatePlayerStatistics(const MatchPlayer& player, bool won);
public:
  GameSession(Container& container, IStatisticsStorage& statistics);
  GameResult Play(const Match& match);
};

#endif // MIPT_CPP_PROJECT1_GAMESESSION_HPP
