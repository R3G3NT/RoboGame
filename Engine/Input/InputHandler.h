#ifndef INPUT_HANDLER_H_
#define INPUT_HANDLER_H_

#include "ControlsConfig.h"

#include <string>

class InputHandler {
private:
    ControlsConfig controls;

public:
    explicit InputHandler(const std::string& config_path = "../config/controls.json");

    Command ReadFromKeyboard() const;
};

#endif