#pragma once
#include <vector>
#include <memory>
#include <string>
#include "command.h"
#include "map_data.h"
#include "positioned_robot.h"
#include "robot_factory.h"
#include "visibility_system.h"
#include "enemy_controller.h"
#include "i_game_observer.h"
#include "i_game_context.h"
#include "i_logger.h"
#include "level_data.h"
#include "difficulty_settings.h"

class GameEngine : public IGameContext {
public:
    enum class GameState {
        kInProgress,
        kLevelCleared,
        kPlayerLost,
        kQuit
    };

    GameEngine(LevelData&& level_data, const DifficultySettings& difficulty, ILogger* logger = nullptr);

    void AddObserver(IGameObserver* observer);
    void RequestRender();
    void Step(Command command);

    bool CastPlayerAbility(size_t ability_index, int target_x = 0, int target_y = 0);
    bool UsePlayerItem(size_t item_index);
    void AddStartingAbility(std::unique_ptr<IAbility> ability);
    bool ApplyLevelUpChoice(bool learn_new, size_t choice_index);

    void LoadNextLevel(LevelData&& next_level);
    void RestoreFromSave(MapData&& map,
                         PositionedRobot&& player,
                         std::vector<PositionedRobot>&& enemies,
                         std::vector<RobotFactory>&& factories,
                         const DifficultySettings& difficulty,
                         int player_moves_left,
                         int abilities_used_this_turn,
                         int current_level_number);

    bool IsCellFreeAndPassable(int x, int y) const override;
    void MoveRobot(Robot& robot, int target_x, int target_y) override;
    std::vector<PositionedRobot*> GetRobotsInRadius(int center_x, int center_y, int radius) override;
    PositionedRobot* GetRobotAt(int x, int y) override;
    bool GetRobotCoords(const Robot& robot, int& out_x, int& out_y) const override;

    bool IsGameRunning() const;
    bool IsLevelCleared() const;
    bool IsFactoryAt(int x, int y) const;
    bool IsCellVisible(int x, int y) const;

    GameState state() const;
    const MapData& map() const;
    const PositionedRobot& player() const;
    const std::vector<PositionedRobot>& enemies() const;
    const std::vector<RobotFactory>& factories() const;
    const DifficultySettings& difficulty() const;
    int player_moves_left() const;
    int abilities_used_this_turn() const;
    int current_level_number() const;
    void set_current_level_number(int num);
    const std::string& last_status_message() const;

private:
    MapData map_;
    PositionedRobot player_{Robot(false), 0, 0};
    std::vector<PositionedRobot> enemies_;
    std::vector<RobotFactory> factories_;
    DifficultySettings difficulty_;
    GameState state_ = GameState::kInProgress;
    int players_move_left_ = 0;
    int abilities_used_this_turn_ = 0;
    int current_level_number_ = 1;
    std::string last_status_message_;

    VisibilitySystem visibility_system_;
    EnemyController enemy_controller_;
    std::vector<IGameObserver*> observers_;
    ILogger* logger_ = nullptr;

    void ProcessPlayerMove(int dx, int dy);
    void ProcessFactoriesTurn();
    void CleanDeadEnemies();
    void RestoreEnergyAll();
    void CheckEndConditions();
    void ApplyRandomTurnStatusIfNeeded();
    bool FactoryTrySpawnEnemy(const RobotFactory& factory);
    PositionedRobot* GetEnemyAt(int x, int y);
    bool IsOccupiedByEnemy(int x, int y) const;

    void NotifyStateChanged();
    void NotifyGameEnded();
};