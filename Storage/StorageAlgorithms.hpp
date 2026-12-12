#ifndef CPP_PROJECT_STORAGEALGORITHMS_HPP
#define CPP_PROJECT_STORAGEALGORITHMS_HPP

#include <concepts>
#include "IStorage.hpp"

template <StorageKey Key, StorageValue Value, typename Predicate>
requires std::predicate<Predicate&, const Value&>
Value FindValueIf(
    const IStorage<Key, Value>& storage,
    Predicate predicate
);

template <StorageKey Key, StorageValue Value, typename Updater>
requires std::invocable<Updater&, Value&>
void UpdateStored(
    IStorage<Key, Value>& storage,
    const Key& key,
    Updater updater
);

#include "StorageAlgorithms.tpp"

#endif
