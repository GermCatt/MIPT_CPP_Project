#pragma once

#include <memory>
#include <optional>
#include "Console/ConsoleStatus.hpp"
#include "Interfaces/IGameOutput.hpp"

class ConsoleOutput final : public IGameOutput {
public:
    explicit ConsoleOutput(std::shared_ptr<ConsoleStatus> status =
                           std::make_shared<ConsoleStatus>());
    void SetPlayerView(PlayerId player, const PlayerView& view) override;
    void ShowTurn(PlayerId player) override;
    void ShowShotResult(PlayerId player, Position pos, ShotResult result) override;
    void FinalScreen(PlayerId winner) override;

private:
    std::shared_ptr<ConsoleStatus> status_;
    std::optional<PlayerView> human_view_;
    std::optional<BoardInput> incoming_;
    std::string turn_;
    bool shot_made_ = false;
    void Draw(const std::string& message) const;
};
