#ifndef GAME_SAVE_H_
#define GAME_SAVE_H_

#include "Engine/GameEngineState.h"
#include <nlohmann/json.hpp>

struct GameSave {
    GameEngineState engine_state;
};

nlohmann::json ToJson(const GameSave& save);
GameSave FromJson(const nlohmann::json& json_data);

#endif