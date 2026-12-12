#include "GameSave.h"

using json = nlohmann::json;

json ToJson(const GameSave& save) {
    json result;

    // Сохраняем информацию о стратегии.
    result["strategy_type"] = save.strategy_type;
    result["strategy_progress"] = save.strategy_progress;

    // Сохраняем номер текущего хода.
    result["current_move"] = save.engine_state.current_move;

    // Сохраняем поле.
    result["field"]["width"] = save.engine_state.field.width;
    result["field"]["height"] = save.engine_state.field.height;
    result["field"]["grid"] = json::array();

    for (const auto& row : save.engine_state.field.grid) {
        json json_row = json::array();

        for (const auto& cell : row) {
            json json_cell;

            json_cell["terrain"] = cell.terrain;
            json_cell["visible"] = cell.visible;
            json_cell["statuses"] = json::array();

            for (const auto& status : cell.statuses) {
                json_cell["statuses"].push_back({
                    {"name", status.name},
                    {"value", status.value}
                });
            }

            json_row.push_back(json_cell);
        }

        result["field"]["grid"].push_back(json_row);
    }

    // Сохраняем роботов.
    result["robots"] = json::array();

    for (const auto& robot : save.engine_state.robots) {
        json json_robot;

        json_robot["name"] = robot.name;
        json_robot["type"] = robot.type;

        json_robot["hp"] = robot.hp;
        json_robot["max_hp"] = robot.max_hp;
        json_robot["attack_power"] = robot.attack_power;

        json_robot["speed"] = robot.speed;
        json_robot["max_speed"] = robot.max_speed;

        json_robot["energy"] = robot.energy;
        json_robot["max_energy"] = robot.max_energy;

        json_robot["exp"] = robot.exp;
        json_robot["exp_for_next_rank"] = robot.exp_for_next_rank;
        json_robot["rank"] = robot.rank;

        json_robot["x"] = robot.x;
        json_robot["y"] = robot.y;

        // Сохраняем способности.
        json_robot["abilities"] = json::array();

        for (const auto& ability : robot.abilities) {
            json_robot["abilities"].push_back({
                {"name", ability.name},
                {"level", ability.level}
            });
        }

        // Сохраняем статусы.
        json_robot["statuses"] = json::array();

        for (const auto& status : robot.statuses) {
            json_robot["statuses"].push_back({
                {"name", status.name},
                {"value", status.value}
            });
        }

        result["robots"].push_back(json_robot);
    }

    return result;
}

GameSave FromJson(const json& json_data) {
    GameSave save;

    // Загружаем информацию о стратегии.
    save.strategy_type = json_data.at("strategy_type").get<std::string>();

    save.strategy_progress = json_data.at("strategy_progress").get<int>();

    // Загружаем номер текущего хода.
    save.engine_state.current_move = json_data.at("current_move").get<int>();

    // Загружаем поле.
    const auto& field_json = json_data.at("field");

    save.engine_state.field.width = field_json.at("width").get<int>();

    save.engine_state.field.height = field_json.at("height").get<int>();

    for (const auto& json_row : field_json.at("grid")) {
        std::vector<CellState> row;

        for (const auto& json_cell : json_row) {
            CellState cell;

            cell.terrain = json_cell.at("terrain").get<int>();
            cell.visible = json_cell.at("visible").get<bool>();

            for (const auto& json_status : json_cell.at("statuses")) {
                CellStatusState status;

                status.name = json_status.at("name").get<std::string>();

                status.value = json_status.at("value").get<int>();

                cell.statuses.push_back(status);
            }

            row.push_back(cell);
        }

        save.engine_state.field.grid.push_back(row);
    }

    // Загружаем роботов.
    for (const auto& json_robot : json_data.at("robots")) {
        RobotState robot;

        robot.name = json_robot.at("name").get<std::string>();
        robot.type = json_robot.at("type").get<int>();

        robot.hp = json_robot.at("hp").get<int>();
        robot.max_hp = json_robot.at("max_hp").get<int>();
        robot.attack_power = json_robot.at("attack_power").get<int>();

        robot.speed = json_robot.at("speed").get<int>();
        robot.max_speed = json_robot.at("max_speed").get<int>();

        robot.energy = json_robot.at("energy").get<int>();
        robot.max_energy = json_robot.at("max_energy").get<int>();

        robot.exp = json_robot.at("exp").get<int>();
        robot.exp_for_next_rank = json_robot.at("exp_for_next_rank").get<int>();

        robot.rank = json_robot.at("rank").get<int>();

        robot.x = json_robot.at("x").get<int>();
        robot.y = json_robot.at("y").get<int>();

        // Загружаем способности.
        for (const auto& json_ability : json_robot.at("abilities")) {
            AbilityState ability;

            ability.name = json_ability.at("name").get<std::string>();

            ability.level = json_ability.at("level").get<int>();

            robot.abilities.push_back(ability);
        }

        // Загружаем статусы.
        for (const auto& json_status : json_robot.at("statuses")) {
            StatusState status;

            status.name = json_status.at("name").get<std::string>();

            status.value = json_status.at("value").get<int>();

            robot.statuses.push_back(status);
        }

        save.engine_state.robots.push_back(robot);
    }

    return save;
}