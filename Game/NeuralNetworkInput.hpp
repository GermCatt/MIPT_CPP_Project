//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_NEURALNETWORKINPUT_HPP
#define MIPT_CPP_PROJECT1_NEURALNETWORKINPUT_HPP

#include "Interfaces/IShotInput.hpp"
#include "Game/computer_opponent.hpp"

class NeuralNetworkInput final : public IShotInput {
private:
  ComputerOpponent opponent_;
public:
  explicit NeuralNetworkInput(
      ComputerOpponent::Difficulty difficulty
  );
  Position GetShot(const PlayerView& view) override;
};

#endif // MIPT_CPP_PROJECT1_NEURALNETWORKINPUT_HPP
