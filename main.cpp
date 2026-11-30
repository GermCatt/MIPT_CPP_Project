#include <iostream>
#include <memory>
#include <random>
#include <stdexcept>
#include <utility>

#include "Containers/Container.hpp"
#include "Game/Game.hpp"
#include "Game/BoardStage.hpp"
#include "Game/computer_opponent.hpp"
#include "Placement/RandomPlacementProvider.hpp"
#include "common/Config.hpp"

int main() {
  Container container;
  container.Register<RandomPlacementProvider>();
  container.Register<Field>("default", [](Container& c) {
      return c.Create<RandomPlacementProvider>()->CreatePlacement();
  });
  container.Register<Board, Field>();
  container.Register<BoardStage, Board, Board>();

  auto field = container.Create<BoardStage>();

  // TODO: Зарегистрировать реализации IShotInput.
  // TODO: Зарегистрировать реализацию IGameOutput.
  // TODO: Зарегистрировать редактор расстановки.
  // TODO: Создать и запустить Game.


}
