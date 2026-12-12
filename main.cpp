#include "Engine/GameEngine.h"
#include "Engine/Visualizer.h"
#include "Engine/LevelLoader.h"
#include "Engine/Levels/FixedLevelStrategy.h"
#include "Engine/Levels/RandomLevelStrategy.h"
#include "Engine/Levels/InfiniteLevelStrategy.h"
#include "Engine/Game.h"
#include <memory>
#include <cstdlib>
#include <ctime>
#include "iostream"

int main() {
    std::srand(std::time(nullptr));
    Visualizer::InitScreen();

    try {
        FixedLevelStrategy strategy({"../levels/level1.txt", "../levels/level2.txt"});
        Game<FixedLevelStrategy> game(strategy);
        game.Run();
    } 
    catch (const std::exception& e) {
        Visualizer::Shutdown();
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    Visualizer::Shutdown();
    return 0;
}