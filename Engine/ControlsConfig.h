#ifndef CONTROLS_CONFIG_H_
#define CONTROLS_CONFIG_H_

#include "Command.h"
#include <string>
#include <unordered_map>

class ControlsConfig {
private:
    std::unordered_map<int, Command> key_bindings;

    void SetDefaultControls();

    static int ParseKey(const std::string& key);

public:
    ControlsConfig();

    bool LoadFromFile(const std::string& file_path);

    Command GetCommand(int key) const;
};

#endif