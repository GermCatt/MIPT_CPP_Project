//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_IUSERREPOSITORY_HPP
#define MIPT_CPP_PROJECT1_IUSERREPOSITORY_HPP

#include "Profiles/User.hpp"

class IUserRepository {
public:
  virtual User GetUser(UserId id) const = 0;
  virtual User GetUserByName(const UserName& name) const = 0;
  virtual bool Contains(UserId id) const = 0;
  virtual void AddUser(User user) = 0;
  virtual void UpdateUser(User user) = 0;
  virtual ~IUserRepository() = default;
  virtual bool ContainsName(const UserName& name) const = 0;
};

#endif // MIPT_CPP_PROJECT1_IUSERREPOSITORY_HPP
