
#include "TerminalUI.hpp"
#include "Console/ConsoleTerminal.hpp"

#include <cstddef>
#include <exception>
#include <iomanip>
#include <sstream>
#include <utility>

#include <ftxui/component/app.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/component/component_options.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/dom/elements.hpp>

#include "Application/MatchRequest.hpp"
#include "common/Config.hpp"

TerminalUI::TerminalUI(MatchmakingManager& matchmaking,
                       GameSession& session,
                       IAuthorization& authorization,
                       IStatisticsStorage& statistics,
                       const AlgorithmRegistry& algorithms)
    : matchmaking_(matchmaking),
      session_(session),
      authorization_(authorization),
      statistics_(statistics),
      algorithms_(algorithms),
      current_user_(0) {}

int TerminalUI::Choose(const std::string& title,
                       const std::vector<std::string>& labels,
                       const std::vector<std::string>& details) const {
  using namespace ftxui;

  auto app = App::Fullscreen();
  int selected = -1;
  Components buttons;

  for (std::size_t i = 0; i < labels.size(); ++i) {
    buttons.push_back(Button(labels[i], [&, i] {
      selected = static_cast<int>(i);
      app.Exit();
    }, ButtonOption::Animated()));
  }

  auto controls = ftxui::Container::Vertical(std::move(buttons));

  auto view = Renderer(controls, [&] {
    Elements content = {
        text("S E A   B A T T L E") | bold | color(Color::Cyan) | hcenter,
        text("NAVAL STRATEGY GAME") | dim | hcenter,
        separator(),
        text(title) | bold | hcenter,
    };

    for (const auto& line : details) {
      content.push_back(paragraph(line) | hcenter);
    }

    content.push_back(separator());
    content.push_back(controls->Render() | frame | size(HEIGHT, LESS_THAN, 19));
    content.push_back(separator());
    content.push_back(text("Up/Down: move | Enter: select | Esc: back") | dim | hcenter);

    return vbox(std::move(content)) | borderRounded |
           size(WIDTH, EQUAL, 56) | center;
  });

  auto root = CatchEvent(view, [&](Event event) {
    if (event == Event::Escape) {
      selected = -1;
      app.Exit();
      return true;
    }
    return false;
  });

  app.Loop(root);
  return selected;
}

std::string TerminalUI::ReadName(const std::string& title) const {
  using namespace ftxui;

  auto app = App::Fullscreen();
  std::string name;
  std::string error;
  bool submitted = false;

  auto submit = [&] {
    if (name.empty()) {
      error = "Enter a username";
      return;
    }
    submitted = true;
    app.Exit();
  };

 InputOption input_option;
 input_option.multiline = false;
  input_option.on_enter = submit;
  auto input = Input(&name, "Username", input_option);
  auto confirm = Button("Continue", submit, ButtonOption::Animated());
  auto back = Button("Back", app.ExitLoopClosure(), ButtonOption::Animated());
  auto controls = ftxui::Container::Vertical({input, confirm, back});

  auto view = Renderer(controls, [&] {
    return vbox({
        text("S E A   B A T T L E") | bold | color(Color::Cyan) | hcenter,
        separator(),
        text(title) | bold | hcenter,
        text("Enter your username") | dim,
        input->Render() | borderRounded,
        text(error) | color(Color::Red),
        paragraph("Prototype: password verification is not implemented.") | dim,
        separator(),
        confirm->Render(),
        back->Render(),
        separator(),
        text("Tab: move | Enter: select | Esc: back") | dim | hcenter,
    }) | borderRounded | size(WIDTH, EQUAL, 56) | center;
  });

  auto root = CatchEvent(view, [&](Event event) {
    if (event == Event::Escape) {
      app.Exit();
      return true;
    }
    return false;
  });

  app.Loop(root);
  return submitted ? name : std::string{};
}

void TerminalUI::ShowMessage(const std::string& title,
                             const std::vector<std::string>& details) const {
  Choose(title, {"Back"}, details);
}

void TerminalUI::Play() {
  const auto algorithms = algorithms_.GetAll();

  if (algorithms.empty()) {
    ShowMessage("No opponents", {"No algorithms are registered."});
    return;
  }

  std::vector<std::string> labels;
  labels.reserve(algorithms.size() + 1);

  for (const auto& algorithm : algorithms) {
    labels.push_back(algorithm.GetName() + " [" + algorithm.GetId().GetId() + "]");
  }
  labels.push_back("Back");

  const int selected = Choose("SELECT OPPONENT", labels,
                              {"Choose an available algorithm"});

  if (selected < 0 || static_cast<std::size_t>(selected) >= algorithms.size()) {
    return;
  }

  const auto& opponent = algorithms[static_cast<std::size_t>(selected)];
  MatchRequest request(current_user_, MatchPreference::Bot, opponent.GetId());
  auto match = matchmaking_.SubmitRequest(request);

  // Choose() has already returned and restored the terminal.
  // The actual gameplay is handled by the existing game UI.
  auto result = session_.Play(match);

  const bool won = result.GetWinner() == PlayerId::first;
  ShowMessage(won ? "VICTORY" : "DEFEAT",
              {"Opponent: " + opponent.GetName()});
}

void TerminalUI::Login() {
  auto name = ReadName("LOG IN");
  if (name.empty()) {
    return;
  }

  current_user_ = authorization_.Login(UserName(name), Config::test_password);
  current_name_ = std::move(name);
}

void TerminalUI::Register() {
  auto name = ReadName("CREATE PROFILE");
  if (name.empty()) {
    return;
  }

  current_user_ = authorization_.Register(UserName(name), Config::test_password);
  current_name_ = std::move(name);
}

void TerminalUI::Logout() {
  current_user_ = UserId(0);
  current_name_.clear();
}

void TerminalUI::ShowStatistics() const {
  const auto stats = statistics_.GetStatistics(current_user_);
  std::ostringstream rate;
  rate << std::fixed << std::setprecision(1) << stats.GetWinRate() * 100.0 << '%';

  ShowMessage("MY STATISTICS", {
      "Profile: " + current_name_,
      "Games: " + std::to_string(stats.GetGamesCount()),
      "Wins: " + std::to_string(stats.GetWins()),
      "Losses: " + std::to_string(stats.GetLosses()),
      "Win rate: " + rate.str(),
  });
}

void TerminalUI::Run() {
  enum class Action { Play, Login, Register, Statistics, Logout, Exit };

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

    const std::string profile = current_user_.IsGuest() ? "Guest" : current_name_;
    const int selected = Choose("MAIN MENU", labels, {"Profile: " + profile});

    if (selected < 0 || static_cast<std::size_t>(selected) >= actions.size()) {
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