#include "Authorization.hpp"
#include "common/errors.hpp"
#include <random>
#include <limits>

Authorization::Authorization(IUserRepository& users, IStatisticsStorage& statistics)
    : users_(users), statistics_(statistics) {}

UserId Authorization::GenerateUserId() const {static thread_local std::mt19937 generator(std::random_device{}());
  std::uniform_int_distribution<int> distribution(1, std::numeric_limits<int>::max());
  UserId id(distribution(generator));
  while (users_.Contains(id)) {
    id = UserId(distribution(generator));
  }
  return id;
}

UserId Authorization::Login(const UserName& name, const std::string&) const {
  return users_.GetUserByName(name).GetId();
}

UserId Authorization::Register(const UserName& name, const std::string&) {
  if (users_.ContainsName(name)) {
    throw InvalidArgumentError("Username already exists");
  }
  UserId id = GenerateUserId();
  users_.AddUser(User(id, name));
  statistics_.AddStatistics(id, Statistics{});
  return id;
}