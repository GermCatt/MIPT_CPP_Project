#include "Algorithm.hpp"
#include "common/errors.hpp"
#include <utility>

Algorithm::Algorithm(AlgorithmId id, std::string name)
    : id_(std::move(id)),
      name_(std::move(name)) {
  if (name_.empty()) {
    throw InvalidArgumentError("Algorithm name is empty");
  }
}

const AlgorithmId& Algorithm::GetId() const {
  return id_;
}

const std::string& Algorithm::GetName() const {
  return name_;
}