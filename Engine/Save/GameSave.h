#ifndef GAME_SAVE_H_
#define GAME_SAVE_H_

#include "Engine/GameEngineState.h"
#include <string>
#include <nlohmann/json.hpp>

struct GameSave {
    GameEngineState engine_state;

    std::string strategy_type;
    int strategy_progress = 0;
};

nlohmann::json ToJson(const GameSave& save);
GameSave FromJson(const nlohmann::json& json_data);

#endif