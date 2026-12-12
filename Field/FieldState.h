#ifndef FIELD_STATE_H_
#define FIELD_STATE_H_

#include <vector>
#include <string>

// Состояние статуса на клетке
struct CellStatusState {
    std::string name;
    int value;
};

// Состояние одной клетки
struct CellState {
    int terrain;
    bool visible;

    std::vector<CellStatusState> statuses;
};

// Полное состояние поля
struct FieldState {
    int width;
    int height;

    std::vector<std::vector<CellState>> grid;
};

#endif