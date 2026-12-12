#ifndef LEVEL_LOADER_H_
#define LEVEL_LOADER_H_

#include <vector>
#include <string>
#include <memory>

class GameEngine;
class Robot;
class Cell;
class IAbility;

class LevelLoader {
private:
    static std::shared_ptr<IAbility> ShowAbilitySelectionMenu();
    static void GenerateOneRandomStatus(Cell& cell);

public:
    static void Load(
        GameEngine& engine,
        const std::vector<std::string>& level,
        int difficulty,
        std::shared_ptr<Robot> player = nullptr
    );
};

#endif