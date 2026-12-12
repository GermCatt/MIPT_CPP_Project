#pragma once

#include <memory>
#include "Console/ConsoleStatus.hpp"
#include "Interfaces/IShotInput.hpp"

class ConsoleInput final : public IShotInput {
public:
    explicit ConsoleInput(std::shared_ptr<const ConsoleStatus> status =
                          std::make_shared<ConsoleStatus>());
    Position GetShot(const PlayerView& view) override;

private:
    std::shared_ptr<const ConsoleStatus> status_;
    Position cursor_{0, 0};
};
