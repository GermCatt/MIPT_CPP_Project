//
// Created by Леонид Наумов on 30.11.2026.
//

#ifndef MIPT_CPP_PROJECT1_PLACEMENTDRAFT_HPP
#define MIPT_CPP_PROJECT1_PLACEMENTDRAFT_HPP
#include "common/Field.hpp"
#include "common/game_types.hpp"

class PlacementDraft {
private:
    Field field_;
public:
    PlacementDraft();
    bool CanPlaceShip(Position pos, int length, bool horizontal) const;
    bool PlaceShip(Position pos, int length, bool horizontal) const;
    bool RemoveShip(Position pos);
    int GetRemainingShips(int length) const;
    bool IsComplete() const;
    const Field& GetField() const;
    void ClearField();
};

#endif // MIPT_CPP_PROJECT1_PLACEMENTDRAFT_HPP
