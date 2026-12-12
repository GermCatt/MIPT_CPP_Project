#pragma once

#include "Interfaces/IPlacementProvider.hpp"

class ConsolePlacementEditor final : public IPlacementProvider {
public:
    std::unique_ptr<Field> CreatePlacement() override;
};
