//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_ALGORITHMREGISTRY_HPP
#define MIPT_CPP_PROJECT1_ALGORITHMREGISTRY_HPP

#include <memory>
#include <vector>
#include "Algorithm.hpp"
#include "Storage/IStorage.hpp"

class AlgorithmRegistry final {
private:
  std::unique_ptr<IStorage<AlgorithmId, Algorithm>> storage_;
public:
  explicit AlgorithmRegistry(std::unique_ptr<IStorage<AlgorithmId, Algorithm>> storage);
  void AddAlgorithm(Algorithm algorithm);
  Algorithm GetAlgorithm(const AlgorithmId& id) const;
  bool Contains(const AlgorithmId& id) const;
  std::vector<Algorithm> GetAll() const;
};

#endif // MIPT_CPP_PROJECT1_ALGORITHMREGISTRY_HPP
