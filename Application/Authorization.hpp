//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_AUTHORIZATION_HPP
#define MIPT_CPP_PROJECT1_AUTHORIZATION_HPP

#include "Interfaces/IAuthorization.hpp"
#include "Interfaces/IUserRepository.hpp"
#include "Interfaces/IStatisticsStorage.hpp"

class Authorization final : public IAuthorization {
private:
  IUserRepository& users_;
  IStatisticsStorage& statistics_;
  UserId GenerateUserId() const;

public:
  Authorization(IUserRepository& users, IStatisticsStorage& statistics);
  UserId Login(const UserName& name, const std::string& password) const override;
  UserId Register(const UserName& name, const std::string& password) override;
};

#endif // MIPT_CPP_PROJECT1_AUTHORIZATION_HPP
