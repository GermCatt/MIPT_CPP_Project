//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_STATISTISTICS_HPP
#define MIPT_CPP_PROJECT1_STATISTISTICS_HPP

class Statistics final {
private:
  int wins_ = 0;
  int losses_ = 0;
public:
  void AddWin();
  void AddLoss();
  int GetWins() const;
  int GetLosses() const;
  int GetGamesCount() const;
  double GetWinRate() const;
};

#endif // MIPT_CPP_PROJECT1_STATISTISTICS_HPP
