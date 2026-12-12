#include "FixedLevelStrategy.h"

#include <fstream>
#include <stdexcept>

FixedLevelStrategy::FixedLevelStrategy(const std::vector<std::string>& level_files)
    : level_files(level_files) {}

bool FixedLevelStrategy::HasNextLevel() const {
    return current_level < level_files.size();
}

LevelData FixedLevelStrategy::GetNextLevel() {
    if (!HasNextLevel()) {
        throw std::out_of_range("No more levels available");
    }

    const std::string& file_path = level_files[current_level];

    std::ifstream file(file_path);

    if (!file.is_open()) {
        throw std::runtime_error("Failed to open level file: " + file_path);
    }

    LevelData level;
    std::string line;

    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        level.map.push_back(line);
    }

    if (level.map.empty()) {
        throw std::runtime_error("Level file is empty: " + file_path);
    }

    level.difficulty = 1;

    current_level++;

    return level;
}

int FixedLevelStrategy::GetProgress() const {
    return current_level;
}

void FixedLevelStrategy::SetProgress(int progress) {
    if (progress < 0 || progress > static_cast<int>(level_files.size())) {
        throw std::invalid_argument("Invalid fixed level progress");
    }

    current_level = progress;
}