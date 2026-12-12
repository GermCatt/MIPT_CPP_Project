#include "Registration.hpp"

#include "Game/BoardStage.hpp"
#include "Placement/RandomPlacementProvider.hpp"
#include "Storage/MemoryStorage.hpp"
#include "Profiles/UserRepository.hpp"
#include "Statistics/StatisticsStorage.hpp"
#include "Game/NeuralNetworkInput.hpp"

void RegisterComponents(Container& container) {
  container.Register<IPlacementProvider, RandomPlacementProvider>();
  container.RegisterFactory<Field>("default", [](Container& c) {
        return c.Create<IPlacementProvider>()->CreatePlacement();
      }
  );
  container.Register<Board, Board, Field>();
  container.Register<IGameField, BoardStage, Board, Board>();
  container.Register<IStorage<UserId, User>, MemoryStorage<UserId, User>>();
  container.Register<IStorage<UserId, Statistics>, MemoryStorage<UserId, Statistics>>();
  container.Register<IUserRepository, UserRepository, IStorage<UserId, User>>();
  container.Register<IStatisticsStorage,StatisticsStorage,IStorage<UserId, Statistics>>();
  container.RegisterFactory<IShotInput>("bot", [](Container&) {
        return std::make_unique<NeuralNetworkInput>(ComputerOpponent::Difficulty::Hard);
      }
  );
}