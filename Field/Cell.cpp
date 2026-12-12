#include "Cell.h"
#include "Robot/Robot.h"
#include "Robot/IStatus.h"
#include "Robot/Statuses.h"
#include <stdexcept>
#include <utility>

Cell::Cell(Terrain terrain) : terrain(terrain) {}

Cell::Terrain Cell::GetTerrain() const {
    return terrain;
}

bool Cell::IsWalkable() const {
    return terrain != Terrain::Wall && robot == nullptr;
}

bool Cell::IsVisible() const {
    return visible;
}

void Cell::SetTerrain(Terrain terrain) {
    this->terrain = terrain;
}

void Cell::SetVisible(bool visible) {
    this->visible = visible;
}

Robot* Cell::GetRobot() const { return robot; }

bool Cell::HasRobot() const {
    return robot != nullptr;
}

void Cell::SetRobot(Robot* other) {
    robot = other;
}

void Cell::RemoveRobot() {
    robot = nullptr;
}

void Cell::AddCellStatus(std::shared_ptr<IStatus> status) {
    if (status) {
        cell_statuses.push_back(status);
    }
}

const std::vector<std::shared_ptr<IStatus>>& Cell::GetCellStatuses() const {
    return cell_statuses;
}

void Cell::TransferRandomStatusToRobot(Robot* target_robot) {
    if (!target_robot || cell_statuses.empty()) return;

    int random_idx = std::rand() % cell_statuses.size();
    
    target_robot->ApplyStatus(cell_statuses[random_idx]);
    
    cell_statuses.erase(cell_statuses.begin() + random_idx);
}

CellState Cell::GetState() const {
    CellState state;

    state.terrain = static_cast<int>(terrain);
    state.visible = visible;

    for (const auto& status : cell_statuses) {
        state.statuses.push_back({
            status->GetName(),
            status->GetValue()
        });
    }

    return state;
}

void Cell::RestoreState(const CellState& state) {
    // Проверяем тип клетки
    if (state.terrain < 0 || state.terrain > 2) {
        throw std::invalid_argument("Invalid cell terrain");
    }

    // Временно создаём статусы
    std::vector<std::shared_ptr<IStatus>> new_statuses;

    for (const auto& status_state : state.statuses) {
        std::shared_ptr<IStatus> status;

        if (status_state.name == "Slow" && status_state.value > 0) {
            status = std::make_shared<SlowStatus>(status_state.value);
        }
        else if (status_state.name == "Overload" && status_state.value == 1) {
            status = std::make_shared<OverloadStatus>();
        }
        else if (status_state.name == "Burn" && status_state.value > 0) {
            status = std::make_shared<BurnStatus>(status_state.value);
        }
        else if (status_state.name == "Shield" && status_state.value > 0) {
            status = std::make_shared<ShieldStatus>(status_state.value);
        }
        else {
            throw std::invalid_argument("Invalid cell status");
        }

        new_statuses.push_back(status);
    }

    terrain = static_cast<Terrain>(state.terrain);
    visible = state.visible;
    cell_statuses = std::move(new_statuses);
}