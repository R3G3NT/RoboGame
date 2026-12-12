#ifndef GAME_ENGINE_H_
#define GAME_ENGINE_H_

#include "Field/Field.h"
#include "Robot/Robot.h"
#include "Engine/Input/Command.h"
#include "Engine/Input/InputHandler.h"
#include "GameEngineState.h"
#include <vector>
#include <memory>
#include <string>

class GameEngine {
private:
    InputHandler input_handler;
    std::vector<std::shared_ptr<Robot>> robots;
    std::shared_ptr<Robot> player_ptr = nullptr;
    int last_player_rank = 1;
    int current_move = 1;
    bool quit_requested = false;
    std::string strategy_type;
    int strategy_progress = 0;

    bool HandlePlayerTurn(Command cmd);
    void MovePlayer(int dx, int dy);
    void HandleEnemiesTurn();
    void CleanDeadRobots();
    void ShowMessage(const std::string& message);

public:
    Field field;

    GameEngine(int width, int height);
    ~GameEngine() = default;

    void SpawnRobot(std::shared_ptr<Robot> robot, int x, int y);
    std::pair<int, int> SelectTargetCoordinate();
    bool MoveRobot(int from_x, int from_y, int dx, int dy);
    void UpdateVisibility();
    bool IsQuitRequested() const;

    std::shared_ptr<Robot> GetPlayer() const;

    bool Step();
    bool Run();

    GameEngineState GetState() const;
    void RestoreState(const GameEngineState& state);

    void SetStrategyInfo(const std::string& type, int progress);
    const std::string& GetStrategyType() const;
    int GetStrategyProgress() const;
};

#endif