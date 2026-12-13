#include "Engine/Input/ControlsConfig.h"
#include <gtest/gtest.h>
#include <ncurses.h>
#include <fstream>

TEST(Input, DefaultControlsAreSet) {
    ControlsConfig controls;

    EXPECT_EQ(controls.GetCommand(KEY_UP).type, Command::Type::Move);
    EXPECT_EQ(controls.GetCommand(KEY_DOWN).type, Command::Type::Move);
    EXPECT_EQ(controls.GetCommand(KEY_LEFT).type, Command::Type::Move);
    EXPECT_EQ(controls.GetCommand(KEY_RIGHT).type, Command::Type::Move);

    EXPECT_EQ(controls.GetCommand('\n').type, Command::Type::Wait);
    EXPECT_EQ(controls.GetCommand('q').type, Command::Type::Quit);
    EXPECT_EQ(controls.GetCommand(KEY_F(5)).type, Command::Type::Save);
    EXPECT_EQ(controls.GetCommand(KEY_F(6)).type, Command::Type::Load);
}

TEST(Input, MoveCommandHasCorrectDirection) {
    ControlsConfig controls;

    Command command = controls.GetCommand(KEY_RIGHT);

    EXPECT_EQ(command.dx, 1);
    EXPECT_EQ(command.dy, 0);
}

TEST(Input, LoadCustomControls) {
    const std::string filename = "test_controls.json";

    std::ofstream file(filename);
    file << R"({
        "MOVE_UP": "W",
        "MOVE_DOWN": "S",
        "MOVE_LEFT": "A",
        "MOVE_RIGHT": "D",
        "WAIT": "ENTER",
        "QUIT": "Q",
        "SAVE": "F5",
        "LOAD": "F6",
        "USE_ABILITY_1": "1",
        "USE_ABILITY_2": "2",
        "USE_ABILITY_3": "3",
        "USE_ABILITY_4": "4",
        "TOGGLE_MODE_1": "F1",
        "TOGGLE_MODE_2": "F2",
        "TOGGLE_MODE_3": "F3",
        "TOGGLE_MODE_4": "F4"
    })";
    file.close();

    ControlsConfig controls;

    EXPECT_TRUE(controls.LoadFromFile(filename));

    EXPECT_EQ(controls.GetCommand('w').type, Command::Type::Move);
    EXPECT_EQ(controls.GetCommand('w').dy, -1);

    EXPECT_EQ(controls.GetCommand('d').type, Command::Type::Move);
    EXPECT_EQ(controls.GetCommand('d').dx, 1);

    EXPECT_EQ(controls.GetCommand('q').type, Command::Type::Quit);
    EXPECT_EQ(controls.GetCommand(KEY_F(5)).type, Command::Type::Save);

    std::remove(filename.c_str());
}
