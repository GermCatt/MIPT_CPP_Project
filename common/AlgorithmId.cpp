#include "AlgorithmId.hpp"
#include "common/errors.hpp"
#include <utility>

AlgorithmId::AlgorithmId(std::string id)
    : id_(std::move(id)) {
  if (id_.empty()) {
    throw InvalidArgumentError("Algorithm ID is empty");
  }
}

const std::string& AlgorithmId::GetId() const {
  return id_;
}

bool AlgorithmId::operator==(const AlgorithmId& other) const {
  return id_ == other.id_;
}

bool AlgorithmId::operator<(const AlgorithmId& other) const {
  return id_ < other.id_;
}