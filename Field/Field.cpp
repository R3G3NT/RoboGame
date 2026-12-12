#include "Field.h"
#include <stdexcept>

Field::Field(int width, int height) {
    if (width < 10 || width > 60 || height < 5 || height > 20) {
        throw std::invalid_argument("Invalid field size!");
    }
    this->width = width;
    this->height = height;
    grid.resize(height, std::vector<Cell>(width, Cell(Cell::Terrain::Floor)));
}

int Field::GetWidth() const { return width; }
int Field::GetHeight() const { return height; }

Cell& Field::GetCell(int x, int y) {
    return grid[y][x];
}

bool Field::IsWalkable(int x, int y) const {
    return grid[y][x].IsWalkable();
}

void Field::ClearVisibility() {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (grid[y][x].GetTerrain() == Cell::Terrain::Floor ||
                grid[y][x].GetTerrain() == Cell::Terrain::Swamp) {
                grid[y][x].SetVisible(false);
            }
        }
    }
}

FieldState Field::GetState() const {
    FieldState state;

    state.width = width;
    state.height = height;

    for (int y = 0; y < height; y++) {
        std::vector<CellState> row;

        for (int x = 0; x < width; x++) {
            row.push_back(grid[y][x].GetState());
        }

        state.grid.push_back(row);
    }

    return state;
}

void Field::RestoreState(const FieldState& state) {
    if (state.width < 10 || state.width > 60 ||
        state.height < 5 || state.height > 20 ||
        static_cast<int>(state.grid.size()) != state.height) {
        throw std::invalid_argument("Invalid field state");
    }

    std::vector<std::vector<Cell>> new_grid;

    for (int y = 0; y < state.height; y++) {
        if (static_cast<int>(state.grid[y].size()) != state.width) {
            throw std::invalid_argument("Invalid field row");
        }

        std::vector<Cell> row;

        for (int x = 0; x < state.width; x++) {
            Cell cell(Cell::Terrain::Floor);
            cell.RestoreState(state.grid[y][x]);
            row.push_back(std::move(cell));
        }

        new_grid.push_back(std::move(row));
    }

    width = state.width;
    height = state.height;
    grid = std::move(new_grid);
}