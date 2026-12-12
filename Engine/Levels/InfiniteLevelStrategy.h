
#ifndef INFINITE_LEVEL_STRATEGY_H_
#define INFINITE_LEVEL_STRATEGY_H_

#include "ILevelStrategy.h"

#include <string>
#include <utility>
#include <vector>

class InfiniteLevelStrategy : public ILevelStrategy {
private:
    int current_level = 0;

    int WIDTH = 30;
    int HEIGHT = 12;
    int MAX_DIFFICULTY = 10;

    int RandomNumber(int min, int max);

    bool PlaceObject(LevelData& level, char object, std::vector<std::pair<int, int>>& free_cells);

    void GenerateObstacles(LevelData& level, int count, std::vector<std::pair<int, int>>& free_cells);

    void GenerateStatusCells(LevelData& level, int count, std::vector<std::pair<int, int>>& free_cells);

    void GenerateFriends(LevelData& level, int count, std::vector<std::pair<int, int>>& free_cells);

public:
    bool HasNextLevel() const override;

    LevelData GetNextLevel() override;

    int GetProgress() const override;

    void SetProgress(int progress) override;
};

#endif
