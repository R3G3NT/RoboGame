#ifndef GAME_H_
#define GAME_H_

#include "GameEngine.h"
#include "LevelLoader.h"
#include "Levels/ILevelStrategy.h"

#include <memory>
#include <stdexcept>

template <typename LevelStrategy>
class Game {
private:
    LevelStrategy level_strategy;

public:
    bool quit_requested = false;

    bool IsQuitRequested() const {
        return quit_requested;
    }

    explicit Game(LevelStrategy strategy): level_strategy(strategy) {}

    bool Run() {
        quit_requested = false;
        std::shared_ptr<Robot> player = nullptr;

        while (level_strategy.HasNextLevel()) {
            LevelData level = level_strategy.GetNextLevel();

            if (level.map.empty() || level.map[0].empty()) {
                throw std::runtime_error("Invalid level map");
            }

            int width = level.map[0].size();
            int height = level.map.size();

            GameEngine engine(width, height);

            LevelLoader::Load(
                engine,
                level.map,
                level.difficulty,
                player
            );

            if (!engine.GetPlayer()) {
                throw std::runtime_error("Player was not created");
            }

            bool victory = engine.Run();

            if (engine.IsQuitRequested()) {
                quit_requested = true;
                return false;
            }

            if (!victory) {
                return false;
            }

            player = engine.GetPlayer();
        }

        return true;
    }
};

#endif