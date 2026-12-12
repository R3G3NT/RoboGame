#include "SaveManager.h"

#include <fstream>
#include <stdexcept>

void SaveManager::Save(const GameSave& save, const std::string& filename) {
    std::ofstream file(filename);

    if (!file.is_open()) {
        throw std::runtime_error("Cannot open save file for writing");
    }

    file << ToJson(save).dump(4);

    if (!file.good()) {
        throw std::runtime_error("Error writing save file");
    }
}

GameSave SaveManager::Load(const std::string& filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        throw std::runtime_error("Cannot open save file");
    }

    nlohmann::json json_data;

    try {
        file >> json_data;
    }
    catch (const nlohmann::json::exception& e) {
        throw std::runtime_error(
            std::string("Invalid save file: ") + e.what()
        );
    }

    try {
        return FromJson(json_data);
    }
    catch (const nlohmann::json::exception& e) {
        throw std::runtime_error(
            std::string("Invalid save data: ") + e.what()
        );
    }
}