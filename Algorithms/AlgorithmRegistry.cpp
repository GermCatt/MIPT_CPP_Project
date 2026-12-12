#include "AlgorithmRegistry.hpp"
#include "common/errors.hpp"

#include <utility>

AlgorithmRegistry::AlgorithmRegistry(std::unique_ptr<IStorage<AlgorithmId, Algorithm>> storage)
    : storage_(std::move(storage)) {
  if (!storage_) {
    throw NullDependencyError("Storage is null");
  }
}

void AlgorithmRegistry::AddAlgorithm(Algorithm algorithm) {
  AlgorithmId id = algorithm.GetId();
  storage_->Insert(id, std::move(algorithm));
}

Algorithm AlgorithmRegistry::GetAlgorithm(const AlgorithmId& id) const {
  return storage_->Get(id);
}

bool AlgorithmRegistry::Contains(const AlgorithmId& id) const {
  return storage_->Contains(id);
}

std::vector<Algorithm> AlgorithmRegistry::GetAll() const {
  return storage_->GetAll();
}