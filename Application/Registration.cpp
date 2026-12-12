#include "Registration.hpp"

#include "Game/BoardStage.hpp"
#include "Placement/RandomPlacementProvider.hpp"
#include "Storage/MemoryStorage.hpp"
#include "Profiles/UserRepository.hpp"
#include "Statistics/StatisticsStorage.hpp"
#include "Game/NeuralNetworkInput.hpp"
#include "Algorithms/AlgorithmRegistry.hpp"


#include "Game/TestGameIO.hpp"

void RegisterComponents(Container& container) {
  container.Register<IPlacementProvider, RandomPlacementProvider>();
  container.RegisterFactory<Field>("default", [](Container& c) {
    return c.Create<IPlacementProvider>()->CreatePlacement();});
  container.Register<Board, Board, Field>();
  container.Register<IGameField, BoardStage, Board, Board>();
  container.Register<IStorage<UserId, User>, MemoryStorage<UserId, User>>();
  container.Register<IStorage<UserId, Statistics>, MemoryStorage<UserId, Statistics> >();
  container.Register<IUserRepository, UserRepository, IStorage<UserId, User>>();
  container.Register<IStatisticsStorage, StatisticsStorage, IStorage<UserId, Statistics>>();
  container.Register<IStorage<AlgorithmId, Algorithm>,MemoryStorage<AlgorithmId, Algorithm>>();
  container.Register<AlgorithmRegistry, AlgorithmRegistry, IStorage<AlgorithmId, Algorithm>>();
}

void RegisterAlgorithms(Container& container, AlgorithmRegistry& registry) {
  registry.AddAlgorithm(Algorithm(AlgorithmId("easy"), "Easy Network"));
  container.RegisterFactory<IShotInput>("easy", [](Container&) {
    return std::make_unique<NeuralNetworkInput>( ComputerOpponent::Difficulty::Easy);
  });

  registry.AddAlgorithm(Algorithm(AlgorithmId("hard"), "Hard Network"));
  container.RegisterFactory<IShotInput>("hard", [](Container&) {
    return std::make_unique<NeuralNetworkInput>(ComputerOpponent::Difficulty::Hard);
  });


  container.Register<IShotInput, SimpleConsoleInput>("human");

  container.Register<IGameOutput, SimpleConsoleOutput>();
}