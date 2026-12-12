//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_USERNAME_HPP
#define MIPT_CPP_PROJECT1_USERNAME_HPP

#include <string>
class UserName final {
private:
  std::string value_;
public:
  explicit UserName(std::string value);
  const std::string& GetValue() const;
  bool operator==(const UserName& other) const;
};

#endif // MIPT_CPP_PROJECT1_USERNAME_HPP
