#include "Statistics.hpp"

void Statistics::AddWin() {
  ++wins_;
}

void Statistics::AddLoss() {
  ++losses_;
}

int Statistics::GetWins() const {
  return wins_;
}

int Statistics::GetLosses() const {
  return losses_;
}

int Statistics::GetGamesCount() const {
  return wins_ + losses_;
}

double Statistics::GetWinRate() const {
  if (GetGamesCount() == 0) {
    return 0.0;
  }
  return static_cast<double>(wins_) / GetGamesCount();
}
