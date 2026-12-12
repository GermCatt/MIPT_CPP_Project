#include "TerminalUI.hpp"

#include <algorithm>
#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <utility>

#include "Console/ConsoleTerminal.hpp"
#include "Application/MatchRequest.hpp"
#include "common/Config.hpp"

namespace {

constexpr const char* cyan = "\033[1;36m";
constexpr const char* yellow = "\033[1;33m";
constexpr const char* gray = "\033[90m";
constexpr const char* reset = "\033[0m";

std::string Paint(const std::string& text,
                  const char* color, bool enabled) {
  if (!enabled) {
    return text;
  }

  return std::string(color) + text + reset;
}

void ClearScreen(bool color) {
  if (color) {
    std::cout << "\033[2J\033[H";
  }
}

void PrintBorder(int width, bool color) {
  std::cout << Paint(
      "+" + std::string(width, '-') + "+",
      cyan, color
  ) << '\n';
}

void PrintLine(const std::string& text, int width,
               bool color, const char* text_color = "") {
  int padding = std::max(
      0, width - 2 - static_cast<int>(text.size())
  );

  std::cout << Paint("|", cyan, color)
            << ' '
            << Paint(text, text_color, color)
            << std::string(padding, ' ')
            << ' '
            << Paint("|", cyan, color)
            << '\n';
}

}

TerminalUI::TerminalUI(
    MatchmakingManager& matchmaking,
    GameSession& session,
    IAuthorization& authorization,
    IStatisticsStorage& statistics,
    const AlgorithmRegistry& algorithms
)
    : matchmaking_(matchmaking),
      session_(session),
      authorization_(authorization),
      statistics_(statistics),
      algorithms_(algorithms),
      current_user_(0) {}

int TerminalUI::Choose(
    const std::string& title,
    const std::vector<std::string>& labels,
    const std::vector<std::string>& details
) const {
  using ConsoleTerminal::Key;

  if (labels.empty()) {
    return -1;
  }

  int selected = 0;
  const int count = static_cast<int>(labels.size());
  int width = 42;

  width = std::max(
      width, static_cast<int>(title.size()) + 8
  );

  for (const auto& line : details) {
    width = std::max(
        width, static_cast<int>(line.size()) + 8
    );
  }

  for (const auto& label : labels) {
    width = std::max(
        width, static_cast<int>(label.size()) + 8
    );
  }

  const bool color = ConsoleTerminal::EnableAnsi();

  while (true) {
    ClearScreen(color);

    PrintBorder(width, color);
    PrintLine("SEA BATTLE", width, color, cyan);
    PrintLine(title, width, color, cyan);
    PrintBorder(width, color);

    for (const auto& line : details) {
      PrintLine(line, width, color);
    }

    PrintLine("", width, color);

    for (int i = 0; i < count; ++i) {
      if (i == selected) {
        PrintLine(
            "  [ " + labels[i] + " ]",
            width, color, yellow
        );
      } else {
        PrintLine(
            "    " + labels[i],
            width, color
        );
      }
    }

    PrintLine("", width, color);
    PrintBorder(width, color);

    std::cout << Paint(
        "Arrows - move | Enter - select | Q - back",
        gray, color
    ) << '\n' << std::flush;

    try {
      switch (ConsoleTerminal::ReadKey()) {
        case Key::Up:
          if (selected > 0) {
            --selected;
          }
          break;

        case Key::Down:
          if (selected + 1 < count) {
            ++selected;
          }
          break;

        case Key::Enter:
          return selected;

        default:
          break;
      }
    } catch (const ConsoleTerminal::Cancelled&) {
      return -1;
    }
  }
}

std::string TerminalUI::ReadName(
    const std::string& title
) const {
  const bool color = ConsoleTerminal::EnableAnsi();

  ClearScreen(color);

  PrintBorder(42, color);
  PrintLine("SEA BATTLE", 42, color, cyan);
  PrintLine(title, 42, color, cyan);
  PrintBorder(42, color);

  PrintLine("Enter your username", 42, color);
  PrintLine("Empty input to go back", 42, color, gray);

  PrintBorder(42, color);

  std::cout << "\nUsername: " << std::flush;

  std::string name;

  if (!std::getline(std::cin, name)) {
    return {};
  }

  return name;
}

void TerminalUI::ShowMessage(
    const std::string& title,
    const std::vector<std::string>& details
) const {
  Choose(title, {"Back"}, details);
}

void TerminalUI::Play() {
  const auto algorithms = algorithms_.GetAll();

  if (algorithms.empty()) {
    ShowMessage(
        "No opponents",
        {"No algorithms are registered."}
    );
    return;
  }

  std::vector<std::string> labels;
  labels.reserve(algorithms.size() + 1);

  for (const auto& algorithm : algorithms) {
    labels.push_back(
        algorithm.GetName() + " [" +
        algorithm.GetId().GetId() + "]"
    );
  }

  labels.push_back("Back");

  const int selected = Choose(
      "SELECT OPPONENT",
      labels,
      {"Choose an available algorithm"}
  );

  if (selected < 0 ||
      static_cast<std::size_t>(selected) >= algorithms.size()) {
    return;
  }

  const auto& opponent =
      algorithms[static_cast<std::size_t>(selected)];

  MatchRequest request(
      current_user_,
      MatchPreference::Bot,
      opponent.GetId()
  );

  auto match = matchmaking_.SubmitRequest(request);
  auto result = session_.Play(match);

  const bool won =
      result.GetWinner() == PlayerId::first;

  ShowMessage(
      won ? "VICTORY" : "DEFEAT",
      {"Opponent: " + opponent.GetName()}
  );
}

void TerminalUI::Login() {
  auto name = ReadName("LOG IN");

  if (name.empty()) {
    return;
  }

  current_user_ = authorization_.Login(
      UserName(name), Config::test_password
  );

  current_name_ = std::move(name);
}

void TerminalUI::Register() {
  auto name = ReadName("CREATE PROFILE");

  if (name.empty()) {
    return;
  }

  current_user_ = authorization_.Register(
      UserName(name), Config::test_password
  );

  current_name_ = std::move(name);
}

void TerminalUI::Logout() {
  current_user_ = UserId(0);
  current_name_.clear();
}

void TerminalUI::ShowStatistics() const {
  const auto stats =
      statistics_.GetStatistics(current_user_);

  std::ostringstream rate;

  rate << std::fixed
       << std::setprecision(1)
       << stats.GetWinRate() * 100.0 << '%';

  ShowMessage("MY STATISTICS", {
      "Profile: " + current_name_,
      "Games: " + std::to_string(stats.GetGamesCount()),
      "Wins: " + std::to_string(stats.GetWins()),
      "Losses: " + std::to_string(stats.GetLosses()),
      "Win rate: " + rate.str()
  });
}

void TerminalUI::Run() {
  enum class Action {
    Play,
    Login,
    Register,
    Statistics,
    Logout,
    Exit
  };

  while (true) {
    std::vector<std::pair<std::string, Action>> actions;

    actions.emplace_back("Play against AI", Action::Play);

    if (current_user_.IsGuest()) {
      actions.emplace_back("Log in", Action::Login);
      actions.emplace_back("Create profile", Action::Register);
    } else {
      actions.emplace_back("My statistics", Action::Statistics);
      actions.emplace_back("Log out", Action::Logout);
    }

    actions.emplace_back("Exit", Action::Exit);

    std::vector<std::string> labels;
    labels.reserve(actions.size());

    for (const auto& action : actions) {
      labels.push_back(action.first);
    }

    const std::string profile =
        current_user_.IsGuest() ? "Guest" : current_name_;

    const int selected = Choose(
        "MAIN MENU",
        labels,
        {"Profile: " + profile}
    );

    if (selected < 0 ||
        static_cast<std::size_t>(selected) >= actions.size()) {
      return;
    }

    try {
      switch (actions[static_cast<std::size_t>(selected)].second) {
        case Action::Play:
          Play();
          break;

        case Action::Login:
          Login();
          break;

        case Action::Register:
          Register();
          break;

        case Action::Statistics:
          ShowStatistics();
          break;

        case Action::Logout:
          Logout();
          break;

        case Action::Exit:
          return;
      }
    } catch (const ConsoleTerminal::Cancelled&) {
      continue;
    } catch (const std::exception& error) {
      ShowMessage("ERROR", {error.what()});
    }
  }
}