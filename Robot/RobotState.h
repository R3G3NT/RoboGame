#ifndef ROBOT_STATE_H_
#define ROBOT_STATE_H_

#include <string>
#include <vector>

// Состояние одной способности
struct AbilityState {
    std::string name;
    int level;
};

// Состояние одного статуса
struct StatusState {
    std::string name;
    int value;
};

// Полное состояние робота
struct RobotState {
    std::string name;
    int type;

    int hp;
    int max_hp;

    int attack_power;

    int speed;
    int max_speed;

    int energy;
    int max_energy;

    int exp;
    int exp_for_next_rank;
    int rank;

    int x;
    int y;

    std::vector<AbilityState> abilities;
    std::vector<StatusState> statuses;
};

#endif