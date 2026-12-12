//
// Created by Леонид Наумов on 12.12.2026.
//

#include "ConsoleUI.hpp"

#include "ConsoleUI.hpp"

#include <iostream>
#include <string>

ConsoleUI::ConsoleUI(
    MatchmakingManager& matchmaking,
    GameSession& session
)
    : matchmaking_(matchmaking),
      session_(session) {}

void ConsoleUI::ShowMenu() const {
  std::cout << "\n===== SEA BATTLE =====\n"
            << "1. Play as guest\n"
            << "2. Log in\n"
            << "3. Register\n"
            << "0. Exit\n"
            << "Select option: ";
}

void ConsoleUI::PlayAsGuest() {
  MatchRequest request(UserId(0), MatchPreference::Bot);

  auto match = matchmaking_.SubmitRequest(request);
  session_.Play(match);
}

void ConsoleUI::Run() {
  std::string choice;

  while (true) {
    ShowMenu();

    if (!(std::cin >> choice)) {
      return;
    }

    if (choice == "1") {
      PlayAsGuest();
    } else if (choice == "2" || choice == "3") {
      std::cout << "Not implemented yet\n";
    } else if (choice == "0") {
      return;
    } else {
      std::cout << "Invalid option\n";
    }
  }
}