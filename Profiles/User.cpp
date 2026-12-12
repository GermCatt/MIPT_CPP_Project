#include "User.hpp"
#include <utility>
#include "common/errors.hpp"

User::User(UserId id, UserName name)
    : id_(id), name_(std::move(name)) {
  if (id_.GetId() <= 0) {
    throw InvalidArgumentError("Invalid user ID");
  }
}

UserId User::GetId() const {
  return id_;
}

const UserName& User::GetName() const {
  return name_;
}
