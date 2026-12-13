#include "ControlsConfig.h"
#include <nlohmann/json.hpp>
#include <ncurses.h>
#include <fstream>
#include <iostream>
#include <unordered_set>
#include <cctype>
#include <utility>

using json = nlohmann::json;

ControlsConfig::ControlsConfig() {
    SetDefaultControls();
}

int ControlsConfig::ParseKey(const std::string& key) {
    if (key == "SPACE") return ' ';
    if (key == "ENTER") return '\n';
    if (key == "ESC") return 27;

    if (key == "UP") return KEY_UP;
    if (key == "DOWN") return KEY_DOWN;
    if (key == "LEFT") return KEY_LEFT;
    if (key == "RIGHT") return KEY_RIGHT;

    if (key.size() >= 2 && key[0] == 'F') {
        int number = std::stoi(key.substr(1));

        if (number >= 1 && number <= 6) {
            return KEY_F(number);
        }
    }

    if (key.size() == 1) {
        unsigned char ch = static_cast<unsigned char>(key[0]);

        if (std::isalnum(ch)) {
            return std::tolower(ch);
        }
    }

    throw std::runtime_error("Unknown key: " + key);
}

void ControlsConfig::SetDefaultControls() {
    key_bindings.clear();

    key_bindings[KEY_UP] = {Command::Type::Move, 0, -1};
    key_bindings[KEY_DOWN] = {Command::Type::Move, 0, 1};
    key_bindings[KEY_LEFT] = {Command::Type::Move, -1, 0};
    key_bindings[KEY_RIGHT] = {Command::Type::Move, 1, 0};

    key_bindings['\n'] = {Command::Type::Wait};
    key_bindings['q'] = {Command::Type::Quit};

    key_bindings[KEY_F(5)] = {Command::Type::Save};
    key_bindings[KEY_F(6)] = {Command::Type::Load};

    for (int i = 0; i < 4; i++) {
        key_bindings['1' + i] = {Command::Type::UseAbility, 0, 0, i};
    }

    for (int i = 1; i <= 4; i++) {
        key_bindings[KEY_F(i)] = {Command::Type::ToggleMode, 0, 0, 0, i};
    }
}

bool ControlsConfig::LoadFromFile(const std::string& file_path) {
    try {
        std::ifstream file(file_path);

        if (!file.is_open()) {
            throw std::runtime_error("Cannot open controls file");
        }

        json config;
        file >> config;

        if (!config.is_object()) {
            throw std::runtime_error("Invalid JSON format");
        }

        const std::unordered_set<std::string> required_commands = {
            "MOVE_UP", "MOVE_DOWN", "MOVE_LEFT", "MOVE_RIGHT",
            "WAIT", "QUIT", "SAVE", "LOAD",
            "USE_ABILITY_1", "USE_ABILITY_2",
            "USE_ABILITY_3", "USE_ABILITY_4",
            "TOGGLE_MODE_1", "TOGGLE_MODE_2",
            "TOGGLE_MODE_3", "TOGGLE_MODE_4"
        };

        if (config.size() != required_commands.size()) {
            throw std::runtime_error("Incorrect number of commands");
        }

        std::unordered_map<int, Command> new_bindings;

        for (const auto& name : required_commands) {
            if (!config.contains(name)) {
                throw std::runtime_error("Missing command: " + name);
            }

            const auto& value = config[name];

            if (!value.is_string()) {
                throw std::runtime_error("Invalid key for: " + name);
            }

            int key = ParseKey(value.get<std::string>());

            if (new_bindings.contains(key)) {
                throw std::runtime_error("Key is already assigned");
            }

            Command command{};

            if (name == "MOVE_UP") {
                command.type = Command::Type::Move;
                command.dy = -1;
            }
            else if (name == "MOVE_DOWN") {
                command.type = Command::Type::Move;
                command.dy = 1;
            }
            else if (name == "MOVE_LEFT") {
                command.type = Command::Type::Move;
                command.dx = -1;
            }
            else if (name == "MOVE_RIGHT") {
                command.type = Command::Type::Move;
                command.dx = 1;
            }
            else if (name == "WAIT") {
                command.type = Command::Type::Wait;
            }
            else if (name == "QUIT") {
                command.type = Command::Type::Quit;
            }
            else if (name == "SAVE") {
                command.type = Command::Type::Save;
            }
            else if (name == "LOAD") {
                command.type = Command::Type::Load;
            }
            else if (name.starts_with("USE_ABILITY_")) {
                command.type = Command::Type::UseAbility;
                command.ability_index = std::stoi(name.substr(12)) - 1;
            }
            else if (name.starts_with("TOGGLE_MODE_")) {
                command.type = Command::Type::ToggleMode;
                command.mode_index = std::stoi(name.substr(12));
            }

            new_bindings[key] = command;
        }

        key_bindings = std::move(new_bindings);
        return true;
    }
    catch (const std::exception& e) {
        printw("\r\n\nControls error: %s\n", e.what());
        printw("\rDefault controls will be used.\n");
        getch();

        SetDefaultControls();
        return false;
    }
}

Command ControlsConfig::GetCommand(int key) const {
    auto it = key_bindings.find(key);

    if (it == key_bindings.end()) {
        return Command{};
    }

    return it->second;
}
