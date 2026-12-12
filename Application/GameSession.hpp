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

class GameSession final {
private:
  Container& container_;
  std::unique_ptr<IShotInput> CreateInput(ControlType type);
public:
  explicit GameSession(Container& container);

  GameResult Play(const Match& match);
};

#endif

#endif // MIPT_CPP_PROJECT1_GAMESESSION_HPP
