//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_STORAGECONCEPTS_HPP
#define MIPT_CPP_PROJECT1_STORAGECONCEPTS_HPP

#include <concepts>

template <typename T>
concept StorageKey = std::copy_constructible<T> &&
    requires(const T& a, const T& b) {
  { a < b } -> std::convertible_to<bool>;
    };
template <typename T>
concept StorageValue = std::copyable<T>;

#endif // MIPT_CPP_PROJECT1_STORAGECONCEPTS_HPP
