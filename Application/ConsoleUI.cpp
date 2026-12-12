#include "ConsoleUI.hpp"

#include <iostream>
#include <string>

#include "common/Config.hpp"
#include "common/errors.hpp"

ConsoleUI::ConsoleUI(
    MatchmakingManager& matchmaking,
    GameSession& session,
    IAuthorization& authorization,
    IStatisticsStorage& statistics
)
    : matchmaking_(matchmaking),
      session_(session),
      authorization_(authorization),
      statistics_(statistics),
      current_user_(0) {}

void ConsoleUI::ShowMenu() const {
  std::cout << "\n===== SEA BATTLE =====\n";

  if (current_user_.IsGuest()) {
    std::cout << "1. Play as guest\n"
              << "2. Log in\n"
              << "3. Register\n";
  } else {
    std::cout << "1. Play\n"
              << "2. My statistics\n"
              << "3. Log out\n";
  }

  std::cout << "0. Exit\n"
            << "Select option: ";
}

void ConsoleUI::Play() {
  MatchRequest request(
      current_user_,
      MatchPreference::Bot
  );

  auto match = matchmaking_.SubmitRequest(request);
  session_.Play(match);
}

void ConsoleUI::Login() {
  std::string name;

  std::cout << "Username: ";

  if (!(std::cin >> name)) {
    return;
  }

  current_user_ = authorization_.Login(
      UserName(name),
      Config::test_password
  );

  std::cout << "Welcome, " << name << "!\n";
}

void ConsoleUI::Register() {
  std::string name;

  std::cout << "Username: ";

  if (!(std::cin >> name)) {
    return;
  }

  current_user_ = authorization_.Register(
      UserName(name),
      Config::test_password
  );

  std::cout << "Account created!\n";
}

void ConsoleUI::Logout() {
  current_user_ = UserId(0);
}

void ConsoleUI::ShowStatistics() const {
  auto stats = statistics_.GetStatistics(current_user_);

  std::cout << "\n===== STATISTICS =====\n"
            << "Games: " << stats.GetGamesCount() << '\n'
            << "Wins: " << stats.GetWins() << '\n'
            << "Losses: " << stats.GetLosses() << '\n'
            << "Win rate: "
            << stats.GetWinRate() * 100 << "%\n";
}

void ConsoleUI::Run() {
  std::string choice;

  while (true) {
    ShowMenu();

    if (!(std::cin >> choice)) {
      return;
    }

    try {
      if (choice == "0") {
        return;
      } else if (choice == "1") {
        Play();
      } else if (choice == "2") {
        if (current_user_.IsGuest()) {
          Login();
        } else {
          ShowStatistics();
        }
      } else if (choice == "3") {
        if (current_user_.IsGuest()) {
          Register();
        } else {
          Logout();
        }
      } else {
        std::cout << "Invalid option\n";
      }
    } catch (const CommonError& error) {
      std::cout << error.what() << '\n';
    }
  }
}