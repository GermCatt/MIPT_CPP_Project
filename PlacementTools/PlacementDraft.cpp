//
// Created by Леонид Наумов on 30.11.2026.
//

#include "PlacementDraft.hpp"
#include "common/Config.hpp"
#include "common/CellType.hpp"
#include "common/validate.hpp"
#include "common/errors.hpp"
#include <utility>
#include <algorithm>

PlacementDraft::PlacementDraft()
  : field_(Config::board_size, std::vector<CellType>(Config::board_size, CellType::Empty)) {}

const Field& PlacementDraft::GetField() const {
  return field_;
}

void PlacementDraft::ClearField() {
  for (auto& row : field_) {
    for (auto& cell : row) {
      cell = CellType::Empty;
    }
  }
}

bool PlacementDraft::IsComplete() const {
  try {
    Validate::ValidatePlacement(field_);
    return true;
  } catch (const ValidationFailError&) {
    return false;
  }
}

int PlacementDraft::GetRemainingShips(int length) const {
  if (length < 1 || length > 4) {
    throw InvalidArgumentError("Некоректная длина корабля");
  }
  const int expected[] = {
    0,
    Config::single_deck,
    Config::double_deck,
    Config::three_deck,
    Config::four_deck
  };
  CellType type = static_cast<CellType>(length);
  int count = 0;
  for (const auto& row : field_) {
    for (const auto& cell : row) {
      if (cell == type) {
        ++count;
      }
    }
  }
  return expected[length] - count / length;
}

bool PlacementDraft::CanPlaceShip(Position pos, int length, bool horizontal) const {
  constexpr int size = Config::board_size;
  if (length < 1 || length > 4 || GetRemainingShips(length) <= 0) {
    return false;
  }
  if (pos.x < 0 || pos.y < 0 || pos.x >= size || pos.y >= size) {
    return false;
  }
  int bottom = horizontal ? pos.y : pos.y + length - 1;
  int right = horizontal ? pos.x + length - 1 : pos.x;
  if (bottom >= size || right >= size) {
    return false;
  }
  for (int r = std::max(0, pos.y - 1); r <= std::min(size - 1, bottom + 1); ++r) {
    for (int c = std::max(0, pos.x - 1); c <= std::min(size - 1, right + 1); ++c) {
      if (field_[r][c] != CellType::Empty) {
        return false;
      }
    }
  }
  return true;
}

bool PlacementDraft::PlaceShip(Position pos, int length, bool horizontal) {
  if (!CanPlaceShip(pos, length, horizontal)) {
    return false;
  }
  CellType type = static_cast<CellType>(length);
  for (int i = 0; i < length; ++i) {
    int x = pos.x + (horizontal ? i : 0);
    int y = pos.y + (horizontal ? 0 : i);
    field_[y][x] = type;
  }
  return true;
}

bool PlacementDraft::RemoveShip(Position pos) {
  int x = pos.x;
  int y = pos.y;
  const int size = Config::board_size;
  if (x < 0 || y < 0 || x >= size || y >= size) {
    return false;
  }
  const CellType ship = field_[y][x];
  if (ship == CellType::Empty) {
    return false;
  }
  const auto is_deck = [&](int col, int row) {
    if (col < 0 || row < 0 ||
        col >= size || row >= size) {
      return false;
        }
    return field_[row][col] == ship;
  };
  const bool horizontal = is_deck(x - 1, y) || is_deck(x + 1, y);
  const int dx = horizontal ? 1 : 0;
  const int dy = horizontal ? 0 : 1;
  while (is_deck(x - dx, y - dy)) {
    x -= dx;
    y -= dy;
  }
  const int length = static_cast<int>(ship);
  for (int deck = 0; deck < length; ++deck) {
    field_[y + deck * dy][x + deck * dx] = CellType::Empty;
  }
  return true;
}