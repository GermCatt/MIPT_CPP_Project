#ifndef MIPT_CPP_PROJECT1_ALGORITHM_HPP
#define MIPT_CPP_PROJECT1_ALGORITHM_HPP

#include <string>
#include "common/AlgorithmId.hpp"

class Algorithm final {
private:
  AlgorithmId id_;
  std::string name_;
public:
  Algorithm(AlgorithmId id, std::string name);
  const AlgorithmId& GetId() const;
  const std::string& GetName() const;
};

#endif // MIPT_CPP_PROJECT1_ALGORITHM_HPP
