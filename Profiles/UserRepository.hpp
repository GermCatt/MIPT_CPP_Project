//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_USERREPOSITORY_HPP
#define MIPT_CPP_PROJECT1_USERREPOSITORY_HPP

#include <memory>
#include "Interfaces/IUserRepository.hpp"
#include "Storage/IStorage.hpp"

class UserRepository final : public IUserRepository {
private:
  std::unique_ptr<IStorage<UserId, User>> storage_;
public:
  explicit UserRepository(std::unique_ptr<IStorage<UserId, User>> storage);
  User GetUser(UserId id) const override;
  User GetUserByName(const UserName& name) const override;
  bool Contains(UserId id) const override;
  void AddUser(User user) override;
  void UpdateUser(User user) override;
  bool ContainsName(const UserName& name) const override;
};

#endif // MIPT_CPP_PROJECT1_USERREPOSITORY_HPP
