#ifndef RANDOM_LEVEL_STRATEGY_H_
#define RANDOM_LEVEL_STRATEGY_H_

#include "ILevelStrategy.h"

#include <cstdlib>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

template <int N>
class RandomLevelStrategy : public ILevelStrategy {
private:
    int current_level = 0;

    int WIDTH = 30;
    int HEIGHT = 12;
    int MAX_DIFFICULTY = 10;

    int RandomNumber(int min, int max) {
        return (std::rand() % (max - min + 1)) + min;
    }

    bool PlaceObject(LevelData& level, char object, std::vector<std::pair<int, int>>& free_cells) {
        if (free_cells.empty()) {
            return false;
        }

        // Выбираем случайную свободную клетку.
        int index = RandomNumber(0, static_cast<int>(free_cells.size()) - 1);

        int x = free_cells[index].first;
        int y = free_cells[index].second;

        level.map[y][x] = object;

        // Удаляем занятую клетку из списка.
        free_cells[index] = free_cells.back();
        free_cells.pop_back();

        return true;
    }

    void GenerateFriends(LevelData& level, int count, std::vector<std::pair<int, int>>& free_cells) {
        for (int i = 0; i < count && !free_cells.empty(); i++) {
            PlaceObject(level, 'F', free_cells);
    }
}

    void GenerateObstacles(LevelData& level, int count, std::vector<std::pair<int, int>>& free_cells) {
        for (int i = 0; i < count && !free_cells.empty(); i++) {
            PlaceObject(level, '#', free_cells);
        }
    }

    void GenerateStatusCells(LevelData& level, int count, std::vector<std::pair<int, int>>& free_cells) {
        for (int i = 0; i < count && !free_cells.empty(); i++) {
            PlaceObject(level, 'S', free_cells);
        }
    }

public:
    bool HasNextLevel() const override {
        return current_level < N;
    }

    LevelData GetNextLevel() override {
        if (!HasNextLevel()) {
            throw std::out_of_range("No more levels available");
        }

        LevelData level;

        // Определяем сложность.
        int difficulty = current_level + 1;

        if (difficulty > MAX_DIFFICULTY) {
            difficulty = MAX_DIFFICULTY;
        }

        level.difficulty = difficulty;

        level.map = std::vector<std::string>(HEIGHT, std::string(WIDTH, '.'));

        // Создаём границы карты.
        for (int x = 0; x < WIDTH; x++) {
            level.map[0][x] = '#';
            level.map[HEIGHT - 1][x] = '#';
        }

        for (int y = 0; y < HEIGHT; y++) {
            level.map[y][0] = '#';
            level.map[y][WIDTH - 1] = '#';
        }

        std::vector<std::pair<int, int>> free_cells;
        for (int y = 1; y < HEIGHT - 1; y++) {
            for (int x = 1; x < WIDTH - 1; x++) {
                free_cells.push_back({x, y});
            }
        }

        GenerateObstacles(level, 7 + difficulty * 5, free_cells);

        // Размещаем игрока.
        if (!PlaceObject(level, 'R', free_cells)) {
            throw std::runtime_error("Cannot place player");
        }

        GenerateFriends(level, 1, free_cells);

        // Размещаем врагов.
        int enemy_count = 2 + difficulty;

        for (int i = 0; i < enemy_count && !free_cells.empty(); i++) {
            PlaceObject(level, 'E', free_cells);
        }

        GenerateStatusCells(level, 3 + difficulty * 2, free_cells);

        current_level++;

        return level;
    }

    int GetProgress() const override {
        return current_level;
    }

    void SetProgress(int progress) override {
        if (progress < 0 || progress > N) {
            throw std::invalid_argument("Invalid random level progress");
        }

        current_level = progress;
    }
};

#endif