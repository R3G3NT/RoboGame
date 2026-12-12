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

int main() {
    std::srand(std::time(nullptr));
    Visualizer::InitScreen();

    try {
        std::vector<std::string> level = {
            "##################################################",
            "#.............###.F........#############.........#",
            "#..R...S......###...............#####.....S......#",
            "#.............########......S...#####...E......~~#",
            "#.....~~~.....................................~~~#",
            "#....~~~~~...S.......S........#######.....S...~~~#",
            "#.....~~~.....................#..F..#.........~~~#",
            "#......S......###....S........#.....#.........~~~#",
            "#.............###.............##...##..........~~#",
            "#..E...S......###.....E.................E.....####",
            "#.............###...........S....S........S...####",
            "##################################################"
        };

        FixedLevelStrategy strategy({"../levels/level1.txt", "../levels/level2.txt"});
        Game<FixedLevelStrategy> game(strategy);
        game.Run();
    } 
    catch (const std::exception& e) {
        Visualizer::Shutdown();
        return 1;
    }

    Visualizer::Shutdown();
    return 0;
}