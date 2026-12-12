//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_ISTATISTICSSTORAGE_HPP
#define MIPT_CPP_PROJECT1_ISTATISTICSSTORAGE_HPP

#include "common/UserId.hpp"
#include "Statistics/Statistics.hpp"
class IStatisticsStorage {
public:
  virtual Statistics GetStatistics(UserId id) const = 0;
  virtual void AddStatistics(UserId id, Statistics statistics) = 0;
  virtual void UpdateStatistics(UserId id, Statistics statistics) = 0;
  virtual void RecordResult(UserId id, bool won) = 0;
  virtual ~IStatisticsStorage() = default;
};

#endif // MIPT_CPP_PROJECT1_ISTATISTICSSTORAGE_HPP
