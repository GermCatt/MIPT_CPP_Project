//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_TESTGAMEIO_HPP
#define MIPT_CPP_PROJECT1_TESTGAMEIO_HPP

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "Interfaces/IShotInput.hpp"
#include "Interfaces/IGameOutput.hpp"
#include "common/Config.hpp"

class SimpleConsoleInput final : public IShotInput {
public:
  Position GetShot(const PlayerView& view) override {
    while (true) {
      std::cout << "Enter x and y: ";

      std::string line;
      if (!std::getline(std::cin, line)) {
        throw std::runtime_error("Input closed");
      }

      std::istringstream input(line);
      Position pos{};

      if (!(input >> pos.x >> pos.y)) {
        std::cout << "Invalid input\n";
        continue;
      }

      if (pos.x < 0 || pos.x >= Config::board_size ||
          pos.y < 0 || pos.y >= Config::board_size) {
        std::cout << "Invalid position\n";
        continue;
          }

      if (view.GetRadar().GetCell(pos.x, pos.y) !=
          BoardInput::Cell::Unknown) {
        std::cout << "Already shot\n";
        continue;
          }

      return pos;
    }
  }
};

class TestBotInput final : public IShotInput {
public:
  Position GetShot(const PlayerView& view) override {
    const auto& radar = view.GetRadar();

    for (int y = 0; y < Config::board_size; ++y) {
      for (int x = 0; x < Config::board_size; ++x) {
        if (radar.GetCell(x, y) ==
            BoardInput::Cell::Unknown) {
          return {x, y};
            }
      }
    }

    throw std::logic_error("No available shots");
  }
};

class SimpleConsoleOutput final : public IGameOutput {
private:
    static char OwnSymbol(CellType cell) {
        switch (cell) {
            case CellType::Empty: return '.';
            case CellType::Miss:  return 'o';
            case CellType::Hit:   return 'X';
            case CellType::Kill:  return '#';
            default:              return 'S';
        }
    }

    static char RadarSymbol(BoardInput::Cell cell) {
        switch (cell) {
            case BoardInput::Cell::Unknown: return '.';
            case BoardInput::Cell::Miss:    return 'o';
            case BoardInput::Cell::Hit:     return 'X';
            case BoardInput::Cell::Kill:    return '#';
        }

        return '?';
    }

public:
    void SetPlayerView(
        PlayerId player,
        const PlayerView& view
    ) override {
        if (player != PlayerId::first) {
            return;
        }

        std::cout << "\nOwn board              Radar\n";

        for (int y = 0; y < Config::board_size; ++y) {
            for (int x = 0; x < Config::board_size; ++x) {
                std::cout << OwnSymbol(
                    view.GetOwn().GetCell({x, y})
                ) << ' ';
            }

            std::cout << "   ";

            for (int x = 0; x < Config::board_size; ++x) {
                std::cout << RadarSymbol(
                    view.GetRadar().GetCell(x, y)
                ) << ' ';
            }

            std::cout << '\n';
        }
    }

    void ShowTurn(PlayerId player) override {
        std::cout << (
            player == PlayerId::first
                ? "\nYour turn\n"
                : "\nBot turn\n"
        );
    }

    void ShowShotResult(
        PlayerId player,
        Position pos,
        ShotResult result
    ) override {
        std::cout << (
            player == PlayerId::first ? "Player" : "Bot"
        );

        std::cout << " shot (" << pos.x
                  << ", " << pos.y << "): ";

        switch (result) {
            case ShotResult::hit:
                std::cout << "Hit";
                break;
            case ShotResult::kill:
                std::cout << "Kill";
                break;
            case ShotResult::miss:
                std::cout << "Miss";
                break;
            case ShotResult::AlreadyShot:
                std::cout << "Already shot";
                break;
        }

        std::cout << '\n';
    }

    void FinalScreen(PlayerId winner) override {
        std::cout << (
            winner == PlayerId::first
                ? "\nYou won!\n"
                : "\nBot won!\n"
        );
    }
};

#endif // MIPT_CPP_PROJECT1_TESTGAMEIO_HPP
