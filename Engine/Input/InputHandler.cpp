#include "InputHandler.h"
#include <ncurses.h>

InputHandler::InputHandler(const std::string& config_path) {
    controls.LoadFromFile(config_path);
}

Command InputHandler::ReadFromKeyboard() const {
    int key = getch();
    return controls.GetCommand(key);
}