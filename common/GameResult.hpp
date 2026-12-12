
#ifndef MIPT_CPP_PROJECT1_GAMERESULT_HPP
#define MIPT_CPP_PROJECT1_GAMERESULT_HPP

#include "game_types.hpp"
#include "GameRecord.hpp"

class GameResult final {
private:
  PlayerId winner_;
  GameRecord record_;

public:
  GameResult(PlayerId winner, GameRecord record);
  PlayerId GetWinner() const;
  const GameRecord& GetRecord() const;
};

#endif // MIPT_CPP_PROJECT1_GAMERESULT_HPP
