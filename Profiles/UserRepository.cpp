#include "UserRepository.hpp"
#include <utility>
#include "Storage/StorageAlgorithms.hpp"
#include "common/errors.hpp"

UserRepository::UserRepository(std::unique_ptr<IStorage<UserId, User>> storage)
    : storage_(std::move(storage)) {
  if (!storage_) {
    throw InvalidArgumentError("Storage is null");
  }
}

User UserRepository::GetUser(UserId id) const {
  return storage_->Get(id);
}

User UserRepository::GetUserByName(const UserName& name) const {
  return FindValueIf(*storage_, [&name](const User& user) {
      return user.GetName() == name;
  });
}

bool UserRepository::Contains(UserId id) const {
  return storage_->Contains(id);
}

void UserRepository::AddUser(User user) {
  auto id = user.GetId();
  storage_->Insert(id, std::move(user));
}

void UserRepository::UpdateUser(User user) {
  auto id = user.GetId();
  storage_->Update(id, std::move(user));
}

bool UserRepository::ContainsName(const UserName& name) const {
  for (const auto& user : storage_->GetAll()) {
    if (user.GetName() == name) {
      return true;
    }
  }
  return false;
}