//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_IAUTHORIZATION_HPP
#define MIPT_CPP_PROJECT1_IAUTHORIZATION_HPP

#include <string>
#include "common/UserId.hpp"
#include "Profiles/UserName.hpp"

class IAuthorization {
public:
  virtual UserId Login(const UserName& name, const std::string& password) const = 0;
  virtual UserId Register(const UserName& name, const std::string& password) = 0;
  virtual ~IAuthorization() = default;
};

#endif // MIPT_CPP_PROJECT1_IAUTHORIZATION_HPP
