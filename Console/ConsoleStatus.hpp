#pragma once

#include <string>

// Сохраняем результаты обоих игроков при перерисовке курсора.
struct ConsoleStatus {
    std::string human;
    std::string bot;

    std::string Text() const {
        return "  " + human + "\n  " + bot + "\n";
    }
};
