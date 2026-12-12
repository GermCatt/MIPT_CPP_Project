//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_STATISTICSSTORAGE_HPP
#define MIPT_CPP_PROJECT1_STATISTICSSTORAGE_HPP

#include <memory>
#include "Interfaces/IStatisticsStorage.hpp"
#include "Storage/IStorage.hpp"

class StatisticsStorage final : public IStatisticsStorage {
private:
  std::unique_ptr<IStorage<UserId, Statistics>> storage_;
public:
  explicit StatisticsStorage(std::unique_ptr<IStorage<UserId, Statistics>> storage);
  Statistics GetStatistics(UserId id) const override;
  void AddStatistics(UserId id, Statistics statistics) override;
  void UpdateStatistics(UserId id, Statistics statistics) override;
  void RecordResult(UserId id, bool won) override;
};

#endif // MIPT_CPP_PROJECT1_STATISTICSSTORAGE_HPP
