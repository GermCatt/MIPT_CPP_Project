//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_ISTORAGE_HPP
#define MIPT_CPP_PROJECT1_ISTORAGE_HPP

#include "StorageConcepts.hpp"
#include <vector>

template <StorageKey Key, StorageValue Value>
class IStorage {
public:
  virtual void Insert(const Key& key, Value value) = 0;
  virtual Value Get(const Key& key) const = 0;
  virtual bool Contains(const Key& key) const = 0;
  virtual void Update(const Key& key, Value value) = 0;
  virtual void Remove(const Key& key) = 0;
  virtual std::vector<Value> GetAll() const = 0;

  virtual ~IStorage() = default;
};

#endif // MIPT_CPP_PROJECT1_ISTORAGE_HPP
