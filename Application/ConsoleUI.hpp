//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_CONSOLEUI_HPP
#define MIPT_CPP_PROJECT1_CONSOLEUI_HPP

#include "MatchmakingManager.hpp"
#include "GameSession.hpp"
#include "Interfaces/IApplicationUI.hpp"

#include "MatchmakingManager.hpp"
#include "GameSession.hpp"
#include "Interfaces/IApplicationUI.hpp"
#include "Interfaces/IAuthorization.hpp"
#include "Interfaces/IStatisticsStorage.hpp"

class ConsoleUI final : public IApplicationUI {
private:
  MatchmakingManager& matchmaking_;
  GameSession& session_;
  IAuthorization& authorization_;
  IStatisticsStorage& statistics_;

  UserId current_user_;

  void ShowMenu() const;
  void Play();
  void Login();
  void Register();
  void Logout();
  void ShowStatistics() const;

public:
  ConsoleUI(
      MatchmakingManager& matchmaking,
      GameSession& session,
      IAuthorization& authorization,
      IStatisticsStorage& statistics
  );

  void Run() override;
};

#endif // MIPT_CPP_PROJECT1_CONSOLEUI_HPP
