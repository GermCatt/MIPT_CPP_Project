//
// Created by Леонид Наумов on 12.12.2026.
//

#include "UserId.hpp"

UserId::UserId(int id) : id_(id) {}

int UserId::GetId() const {
  return id_;
}

bool UserId::operator==(const UserId& other) const {
  return id_ == other.id_;
}

bool UserId::operator<(const UserId& other) const {
  return id_ < other.id_;
}

bool UserId::IsGuest()  const {
  return id_ == 0;
}