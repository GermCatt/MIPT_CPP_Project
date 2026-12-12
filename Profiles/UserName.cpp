#include "UserName.hpp"
#include <utility>
#include "common/Config.hpp"
#include "common/errors.hpp"

UserName::UserName(std::string value)
    : value_(std::move(value)) {
  if (value_.size() < Config::min_username_length ||
      value_.size() > Config::max_username_length) {
    throw InvalidArgumentError("Invalid username length");
      }
  for (char c : value_) {
    if (!((c >= 'a' && c <= 'z') ||
          (c >= 'A' && c <= 'Z') ||
          (c >= '0' && c <= '9') ||
          c == '_')) {
      "Invalid username character: " +
        std::to_string(static_cast<unsigned char>(c));
          }
  }
}
const std::string& UserName::GetValue() const {
  return value_;
}
bool UserName::operator==(const UserName& other) const {
  return value_ == other.value_;
}
