#include "StatisticsStorage.hpp"
#include <utility>
#include "common/errors.hpp"
#include "Storage/StorageAlgorithms.hpp"

StatisticsStorage::StatisticsStorage(std::unique_ptr<IStorage<UserId, Statistics>> storage)
    : storage_(std::move(storage)) {
  if (!storage_) {
    throw InvalidArgumentError("Storage is null");
  }
}

Statistics StatisticsStorage::GetStatistics(UserId id) const {
  return storage_->Get(id);
}

void StatisticsStorage::AddStatistics(UserId id, Statistics statistics) {
  storage_->Insert(id, std::move(statistics));
}

void StatisticsStorage::UpdateStatistics(UserId id, Statistics statistics) {
  storage_->Update(id, std::move(statistics));
}

void StatisticsStorage::RecordResult(UserId id, bool won) {
  UpdateStored(*storage_, id, [won](Statistics& stats) {
    if (won) {
      stats.AddWin();
    } else {
      stats.AddLoss();
    }
  });
}