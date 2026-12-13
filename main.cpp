#include "Engine/GameEngine.h"
#include "Engine/Visualizer.h"
#include "Engine/LevelLoader.h"
#include "Engine/Menu.h"
#include "Engine/Levels/FixedLevelStrategy.h"
#include "Engine/Levels/RandomLevelStrategy.h"
#include "Engine/Levels/InfiniteLevelStrategy.h"
#include "Engine/Game.h"
#include "Engine/Save/SaveManager.h"
#include "Engine/Save/GameSave.h"

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <exception>
#include <ncurses.h>

int main() {
    std::srand(std::time(nullptr));

    try {
        Visualizer::InitScreen();

        bool running = true;

        while (running) {
            int main_choice = Menu::ShowMainMenu();

            switch (main_choice) {
                case 1: {
                    bool selecting_mode = true;

                    while (selecting_mode) {
                        int mode = Menu::ShowGameModeMenu();

                        try {
                            switch (mode) {
                                case 1: {
                                    FixedLevelStrategy strategy({
                                        "../levels/level1.txt",
                                        "../levels/level2.txt"
                                    });

                                    Game<FixedLevelStrategy> game(strategy);
                                    game.Run();
                                    selecting_mode = false;
                                    break;
                                }

                                case 2: {
                                    RandomLevelStrategy<5> strategy;
                                    Game<RandomLevelStrategy<5>> game(strategy);
                                    game.Run();
                                    selecting_mode = false;
                                    break;
                                }

                                case 3: {
                                    InfiniteLevelStrategy strategy;
                                    Game<InfiniteLevelStrategy> game(strategy);
                                    game.Run();
                                    selecting_mode = false;
                                    break;
                                }

                                case 4:
                                case 0:
                                    selecting_mode = false;
                                    break;

                                default:
                                    break;
                            }
                        }
                        catch (const std::exception& e) {
                            clear();
                            mvprintw(2, 0, "Error: %s", e.what());
                            mvprintw(9, 0, "Press any key to continue...");
                            refresh();
                            getch();
                            selecting_mode = false;
                        }
                    }

                    break;
                }

                case 2: {
                    try {
                        GameSave save = SaveManager::Load("../saves/save.json");

                        if (save.strategy_type == "fixed") {
                            FixedLevelStrategy strategy({
                                "../levels/level1.txt",
                                "../levels/level2.txt"
                            });

                            Game<FixedLevelStrategy> game(strategy);
                            game.RunFromSave();
                        }
                        else if (save.strategy_type == "random") {
                            RandomLevelStrategy<5> strategy;

                            Game<RandomLevelStrategy<5>> game(strategy);
                            game.RunFromSave();
                        }
                        else if (save.strategy_type == "infinite") {
                            InfiniteLevelStrategy strategy;

                            Game<InfiniteLevelStrategy> game(strategy);
                            game.RunFromSave();
                        }
                        else {
                            throw std::runtime_error("Unknown strategy type");
                        }
                    }
                    catch (const std::exception& e) {
                        clear();
                        mvprintw(2, 0, "Load error: %s", e.what());
                        mvprintw(9, 0, "Press any key to continue...");
                        refresh();
                        getch();
                    }

                    break;
                }

                case 3:
                    running = false;
                    break;

                default:
                    break;
            }
        }

        Visualizer::Shutdown();
    }
    catch (const std::exception& e) {
        Visualizer::Shutdown();
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
