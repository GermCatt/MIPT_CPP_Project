//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_CONSOLEUI_HPP
#define MIPT_CPP_PROJECT1_CONSOLEUI_HPP

#include "MatchmakingManager.hpp"
#include "GameSession.hpp"
#include "Interfaces/IApplicationUI.hpp"

class ConsoleUI final : public IApplicationUI {
private:
  MatchmakingManager& matchmaking_;
  GameSession& session_;
  void ShowMenu() const;
  void PlayAsGuest();

public:
  ConsoleUI(
      MatchmakingManager& matchmaking,
      GameSession& session
  );
  void Run() override;
};

#endif // MIPT_CPP_PROJECT1_CONSOLEUI_HPP
