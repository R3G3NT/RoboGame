#include "Engine/Save/SaveManager.h"
#include <gtest/gtest.h>
#include <fstream>
#include <cstdio>
#include <stdexcept>

TEST(Save, SaveAndLoadGame) {
    const std::string filename = "test_save.json";

    GameSave save;
    save.strategy_type = "random";
    save.strategy_progress = 3;

    save.engine_state.current_move = 15;

    save.engine_state.field.width = 2;
    save.engine_state.field.height = 1;

    CellState first_cell;
    first_cell.terrain = 0;
    first_cell.visible = true;
    first_cell.statuses.push_back({"Shield", 2});

    CellState second_cell;
    second_cell.terrain = 1;
    second_cell.visible = false;

    save.engine_state.field.grid = {
        {first_cell, second_cell}
    };

    RobotState robot{};
    robot.name = "Player";
    robot.type = 0;
    robot.hp = 80;
    robot.max_hp = 100;
    robot.attack_power = 20;
    robot.speed = 2;
    robot.max_speed = 3;
    robot.energy = 40;
    robot.max_energy = 60;
    robot.exp = 10;
    robot.exp_for_next_rank = 50;
    robot.rank = 2;
    robot.x = 1;
    robot.y = 0;

    robot.abilities.push_back({"Teleport", 2});
    robot.statuses.push_back({"Burn", 3});

    save.engine_state.robots.push_back(robot);

    SaveManager::Save(save, filename);

    GameSave loaded = SaveManager::Load(filename);

    EXPECT_EQ(loaded.strategy_type, "random");
    EXPECT_EQ(loaded.strategy_progress, 3);

    EXPECT_EQ(loaded.engine_state.current_move, 15);

    EXPECT_EQ(loaded.engine_state.field.width, 2);
    EXPECT_EQ(loaded.engine_state.field.height, 1);

    EXPECT_TRUE(loaded.engine_state.field.grid[0][0].visible);

    ASSERT_EQ(
        loaded.engine_state.field.grid[0][0].statuses.size(), 1
    );

    EXPECT_EQ(
        loaded.engine_state.field.grid[0][0].statuses[0].name,
        "Shield"
    );

    ASSERT_EQ(loaded.engine_state.robots.size(), 1);

    const RobotState& loaded_robot =
        loaded.engine_state.robots[0];

    EXPECT_EQ(loaded_robot.name, "Player");
    EXPECT_EQ(loaded_robot.hp, 80);
    EXPECT_EQ(loaded_robot.rank, 2);
    EXPECT_EQ(loaded_robot.energy, 40);

    ASSERT_EQ(loaded_robot.abilities.size(), 1);

    EXPECT_EQ(loaded_robot.abilities[0].name, "Teleport");
    EXPECT_EQ(loaded_robot.abilities[0].level, 2);

    ASSERT_EQ(loaded_robot.statuses.size(), 1);

    EXPECT_EQ(loaded_robot.statuses[0].name, "Burn");
    EXPECT_EQ(loaded_robot.statuses[0].value, 3);

    std::remove(filename.c_str());
}

TEST(Save, LoadMissingFileThrows) {
    EXPECT_THROW(
        SaveManager::Load("nonexistent_save.json"),
        std::runtime_error
    );
}

TEST(Save, LoadInvalidFileThrows) {
    const std::string filename = "invalid_save.json";

    std::ofstream file(filename);
    file << "{ invalid json }";
    file.close();

    EXPECT_THROW(
        SaveManager::Load(filename),
        std::runtime_error
    );

    std::remove(filename.c_str());
}