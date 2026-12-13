#ifndef GAME_H_
#define GAME_H_

#include "GameEngine.h"
#include "LevelLoader.h"
#include "Levels/ILevelStrategy.h"
#include "Levels/FixedLevelStrategy.h"
#include "Levels/InfiniteLevelStrategy.h"
#include "Levels/RandomLevelStrategy.h"
#include "Save/GameSave.h"
#include "Save/SaveManager.h"

#include <string>
#include <type_traits>
#include <memory>
#include <stdexcept>

template <typename LevelStrategy>
class Game {
private:
    LevelStrategy level_strategy;

    std::string GetStrategyType() const {
        if constexpr (std::is_same_v<LevelStrategy, FixedLevelStrategy>) {
            return "fixed";
        }
        else if constexpr (std::is_same_v<LevelStrategy, InfiniteLevelStrategy>) {
            return "infinite";
        }
        else {
            return "random";
        }
    }

    bool RunLevels(std::shared_ptr<Robot> player) {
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

            engine.SetStrategyInfo(
                GetStrategyType(),
                level_strategy.GetProgress()
            );

            if (!engine.GetPlayer()) {
                throw std::runtime_error("Player was not created");
            }

            bool victory = engine.Run();

            level_strategy.SetProgress(engine.GetStrategyProgress());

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

            engine.SetStrategyInfo(GetStrategyType(), level_strategy.GetProgress());

            if (!engine.GetPlayer()) {
                throw std::runtime_error("Player was not created");
            }

            bool victory = engine.Run();

            level_strategy.SetProgress(engine.GetStrategyProgress());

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

    bool RunFromSave() {
        quit_requested = false;

        try {
            // Читаем сохранение.
            GameSave save = SaveManager::Load("../saves/save.json");

            // Проверяем режим игры.
            if (save.strategy_type != GetStrategyType()) {
                throw std::runtime_error(
                    "Save file belongs to a different game mode"
                );
            }

            // Восстанавливаем прогресс стратегии.
            level_strategy.SetProgress(save.strategy_progress);

            // Создаём движок с размерами сохранённого поля.
            int width = save.engine_state.field.width;
            int height = save.engine_state.field.height;

            GameEngine engine(width, height);

            // Восстанавливаем игровое состояние.
            engine.RestoreState(save.engine_state);

            // Передаём информацию о стратегии движку.
            engine.SetStrategyInfo(
                GetStrategyType(),
                level_strategy.GetProgress()
            );

            // Продолжаем игру с сохранённого места.
            bool victory = engine.Run();

            level_strategy.SetProgress(engine.GetStrategyProgress());

            if (engine.IsQuitRequested()) {
                quit_requested = true;
                return false;
            }

            if (!victory) {
                return false;
            }

            // Получаем игрока и продолжаем со следующего уровня.
            return RunLevels(engine.GetPlayer());
        }
        catch (const std::exception&) {
            throw;
        }
    }
};

#endif