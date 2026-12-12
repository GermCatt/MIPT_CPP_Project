#ifndef MIPT_CPP_PROJECT1_TERMINALUI_HPP
#define MIPT_CPP_PROJECT1_TERMINALUI_HPP

#include <string>
#include <vector>

#include "Algorithms/AlgorithmRegistry.hpp"
#include "Application/GameSession.hpp"
#include "Application/MatchmakingManager.hpp"
#include "Interfaces/IApplicationUI.hpp"
#include "Interfaces/IAuthorization.hpp"
#include "Interfaces/IStatisticsStorage.hpp"
#include "common/UserId.hpp"

class TerminalUI final : public IApplicationUI {
private:
  MatchmakingManager& matchmaking_;
  GameSession& session_;
  IAuthorization& authorization_;
  IStatisticsStorage& statistics_;
  const AlgorithmRegistry& algorithms_;

  UserId current_user_;
  std::string current_name_;

  int Choose(const std::string& title,
             const std::vector<std::string>& labels,
             const std::vector<std::string>& details = {}) const;
  std::string ReadName(const std::string& title) const;
  void ShowMessage(const std::string& title,
                   const std::vector<std::string>& details) const;

  void Play();
  void Login();
  void Register();
  void Logout();
  void ShowStatistics() const;

public:
  TerminalUI(MatchmakingManager& matchmaking,
             GameSession& session,
             IAuthorization& authorization,
             IStatisticsStorage& statistics,
             const AlgorithmRegistry& algorithms);

  void Run() override;
};

#endif
