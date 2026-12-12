//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_ALGORITHMID_HPP
#define MIPT_CPP_PROJECT1_ALGORITHMID_HPP

#include <string>

class AlgorithmId final {
private:
  std::string id_;
public:
  explicit AlgorithmId(std::string id);
  const std::string& GetId() const;
  bool operator==(const AlgorithmId& other) const;
  bool operator<(const AlgorithmId& other) const;
};

#endif // MIPT_CPP_PROJECT1_ALGORITHMID_HPP
