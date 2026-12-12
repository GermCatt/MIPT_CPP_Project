#include "NeuralNetworkInput.hpp"

#include <random>

NeuralNetworkInput::NeuralNetworkInput(ComputerOpponent::Difficulty difficulty)
    : opponent_(difficulty, std::random_device{}()) {}

Position NeuralNetworkInput::GetShot(const PlayerView& view) {
  auto [x, y] = opponent_.ChooseShot(view.GetRadar());
  return {x, y};
}