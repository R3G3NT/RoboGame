#ifndef GAME_ENGINE_STATE_H_
#define GAME_ENGINE_STATE_H_

#include "Field/FieldState.h"
#include "Robot/RobotState.h"

#include <vector>

struct GameEngineState {
    FieldState field;
    std::vector<RobotState> robots;
    int current_move;
};

#endif