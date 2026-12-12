#include <ranges>
#include <utility>
#include "common/errors.hpp"

template <StorageKey Key, StorageValue Value>
void MemoryStorage<Key, Value>::Insert(const Key& key, Value value) {
  if (!storage_.emplace(key, std::move(value)).second) {
    throw DuplicateKeyError("Key already exists");
  }
}


template <StorageKey Key, StorageValue Value>
Value MemoryStorage<Key, Value>::Get(const Key& key) const {
  auto it = storage_.find(key);
  if (it == storage_.end()) {
    throw KeyNotFoundError("Key not found");
  }
  return it->second;
}

template <StorageKey Key, StorageValue Value>
bool MemoryStorage<Key, Value>::Contains(const Key& key) const {
  return storage_.contains(key);
}

template <StorageKey Key, StorageValue Value>
void MemoryStorage<Key, Value>::Update(const Key& key, Value value) {
  auto it = storage_.find(key);
  if (it == storage_.end()) {
    throw  KeyNotFoundError("Key not found");
  }
  it->second = std::move(value);
}

template <StorageKey Key, StorageValue Value>
void MemoryStorage<Key, Value>::Remove(const Key& key) {
  if (storage_.erase(key) == 0) {
    throw KeyNotFoundError("Key not found");
  }
}

template <StorageKey Key, StorageValue Value>
std::vector<Value> MemoryStorage<Key, Value>::GetAll() const {
  auto values = storage_ | std::views::values;
  return std::vector<Value>(values.begin(), values.end());
}