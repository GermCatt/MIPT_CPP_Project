//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_USER_HPP
#define MIPT_CPP_PROJECT1_USER_HPP

#include "common/UserId.hpp"
#include "UserName.hpp"

class User final {
private:
  UserId id_;
  UserName name_;
public:
  User(UserId id, UserName name);
  UserId GetId() const;
  const UserName& GetName() const;
};

#endif // MIPT_CPP_PROJECT1_USER_HPP
