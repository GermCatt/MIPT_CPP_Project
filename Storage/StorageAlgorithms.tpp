//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_STORAGEALGORITHMS_HPP
#define MIPT_CPP_PROJECT1_STORAGEALGORITHMS_HPP

#include <algorithm>
#include <functional>
#include <utility>

#include "common/errors.hpp"

#include <ranges>
#include <functional>
#include <utility>

#include "common/errors.hpp"

template <StorageKey Key, StorageValue Value, typename Predicate>
requires std::predicate<Predicate&, const Value&>
Value FindValueIf(const IStorage<Key, Value>& storage,Predicate predicate) {
  const auto values = storage.GetAll();
  auto filtered = values | std::views::filter(std::ref(predicate));
  if (filtered.empty()) {
    throw InvalidArgumentError("Value not found");
  }
  return *filtered.begin();
}

template <StorageKey Key, StorageValue Value, typename Updater>
requires std::invocable<Updater&, Value&>
void UpdateStored(IStorage<Key, Value>& storage, const Key& key, Updater updater) {
  auto value = storage.Get(key);
  std::invoke(updater, value);
  storage.Update(key, std::move(value));
}

#endif // MIPT_CPP_PROJECT1_STORAGEALGORITHMS_HPP
