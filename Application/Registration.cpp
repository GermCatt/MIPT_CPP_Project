#include "Registration.hpp"
#include "Game/BoardStage.hpp"
#include "Placement/RandomPlacementProvider.hpp"
#include "Storage/MemoryStorage.hpp"
#include "Profiles/UserRepository.hpp"
#include "Statistics/StatisticsStorage.hpp"

void RegisterComponents(Container& container) {
  container.Register<RandomPlacementProvider>();
  container.Register<Field>("default", [](Container& c) {
    return c.Create<RandomPlacementProvider>()->CreatePlacement();
  });
  container.Register<Board, Field>();
  container.Register<BoardStage, Board, Board>();
  container.Register<IUserRepository>(
      "default", [](Container&) {
        return std::make_unique<UserRepository>(
            std::make_unique<MemoryStorage<UserId, User>>()
        );
      }
  );
  container.Register<IStatisticsStorage>(
      "default", [](Container&) {
        return std::make_unique<StatisticsStorage>(
            std::make_unique<MemoryStorage<UserId, Statistics>>()
        );
      }
  );
}