#ifndef COMMAND_H_
#define COMMAND_H_

struct Command {
    enum class Type {
        None,
        Move,
        Wait,
        Quit,
        UseAbility,
        ToggleMode,
        Save,
        Load
    };

    Type type = Type::None;
    int dx = 0;
    int dy = 0;
    int ability_index = 0;
    int mode_index = 0;
};

#endif