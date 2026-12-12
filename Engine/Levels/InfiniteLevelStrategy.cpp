#include "InfiniteLevelStrategy.h"

#include <cstdlib>
#include <stdexcept>

int InfiniteLevelStrategy::RandomNumber(int min, int max) {
    return (std::rand() % (max - min + 1)) + min;
}

bool InfiniteLevelStrategy::PlaceObject(LevelData& level, char object, std::vector<std::pair<int, int>>& free_cells) {
    if (free_cells.empty()) {
        return false;
    }

    // Выбираем случайную свободную клетку.
    int index = RandomNumber(0, static_cast<int>(free_cells.size()) - 1); 

    int x = free_cells[index].first;
    int y = free_cells[index].second;

    level.map[y][x] = object;

    // Удаляем занятую клетку.
    free_cells[index] = free_cells.back();
    free_cells.pop_back();

    return true;
}

void InfiniteLevelStrategy::GenerateObstacles(LevelData& level, int count, std::vector<std::pair<int, int>>& free_cells) {
    for (int i = 0; i < count && !free_cells.empty(); i++) {
        PlaceObject(level, '#', free_cells);
    }
}

void InfiniteLevelStrategy::GenerateStatusCells(LevelData& level, int count, std::vector<std::pair<int, int>>& free_cells) {
    for (int i = 0; i < count && !free_cells.empty(); i++) {
        PlaceObject(level, 'S', free_cells);
    }
}

void InfiniteLevelStrategy::GenerateFriends(LevelData& level, int count, std::vector<std::pair<int, int>>& free_cells) {
    for (int i = 0; i < count && !free_cells.empty(); i++) {
        PlaceObject(level, 'F', free_cells);
    }
}

bool InfiniteLevelStrategy::HasNextLevel() const {
    return true;
}

LevelData InfiniteLevelStrategy::GetNextLevel() {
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

    // Собираем свободные внутренние клетки.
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

    if (current_level < MAX_DIFFICULTY) {
        current_level++;
    }

    return level;
}

int InfiniteLevelStrategy::GetProgress() const {
    return current_level;
}

void InfiniteLevelStrategy::SetProgress(int progress) {
    if (progress < 0 || progress > MAX_DIFFICULTY) {
        throw std::invalid_argument("Invalid infinite level progress");
    }

    current_level = progress;
}