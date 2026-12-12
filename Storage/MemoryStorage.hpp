//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_MEMORYSTORAGE_HPP
#define MIPT_CPP_PROJECT1_MEMORYSTORAGE_HPP

#include <map>
#include <vector>
#include "IStorage.hpp"
#include "StorageConcepts.hpp"

template <StorageKey Key, StorageValue Value>
class MemoryStorage final : public IStorage<Key, Value> {
private:
  std::map<Key, Value> storage_;
public:
  void Insert(const Key& key, Value value) override;
  Value Get(const Key& key) const override;
  bool Contains(const Key& key) const override;
  void Update(const Key& key, Value value) override;
  void Remove(const Key& key) override;
  std::vector<Value> GetAll() const override;
};

#include "MemoryStorage.tpp"

#endif // MIPT_CPP_PROJECT1_MEMORYSTORAGE_HPP
