//
// Created by Леонид Наумов on 12.12.2026.
//

#include "TestGameIO.hpp"
container.Register<IShotInput>(
    "human", [](Container&) {
        return std::make_unique<SimpleConsoleInput>();
    }
);

container.Register<IShotInput>(
    "bot", [](Container&) {
        return std::make_unique<TestBotInput>();
    }
);

container.Register<IGameOutput>(
    "default", [](Container&) {
        return std::make_unique<SimpleConsoleOutput>();
    }
);

container.Register<Game>(
    "default", [](Container& c) {
        return std::make_unique<Game>(
            c.Create<BoardStage>(),
            c.Create<IGameOutput>(),
            c.Create<IShotInput>("human"),
            c.Create<IShotInput>("bot")
        );
    }
);