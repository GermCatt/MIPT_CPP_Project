#include "Registration.hpp"

#include "Game/Game.hpp"
#include "Game/BoardStage.hpp"
#include "Placement/RandomPlacementProvider.hpp"

void RegisterComponents(Container& container) {

  // Расстановка кораблей

  container.Register<RandomPlacementProvider>();

  container.Register<Field>("default", [](Container& c) {
      return c.Create<RandomPlacementProvider>()->CreatePlacement();
  });

  // Игровые доски

  container.Register<Board, Field>();
  container.Register<BoardStage, Board, Board>();


  // Регистрация игры после реализации интерфейсов

};