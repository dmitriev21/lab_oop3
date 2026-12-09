#include "game_engine.h"
#include "constants.h"
#include "level_generator.h"
#include "around_attack_ability.h"
#include "ranged_attack_ability.h"
#include "heal_ability.h"
#include "teleport_ability.h"
#include <algorithm>
#include <cstdlib>
#include <random>

GameEngine::GameEngine(LevelData&& level_data, const DifficultySettings& difficulty, ILogger* logger)
    : map_(std::move(level_data.map)),
      player_(std::move(level_data.player)),
      enemies_(std::move(level_data.enemies)),
      factories_(std::move(level_data.factories)),
      difficulty_(difficulty),
      logger_(logger) {
    players_move_left_ = player_.robot.speed();
    visibility_system_.UpdateExplored(map_, player_.x, player_.y, player_.robot.vision_range());
}

void GameEngine::AddObserver(IGameObserver* observer) {
    if (observer) observers_.push_back(observer);
}

void GameEngine::RequestRender() {
    NotifyStateChanged();
}

void GameEngine::NotifyStateChanged() {
    for (auto* observer : observers_) {
        observer->OnTurnFinished(*this);
    }
}

void GameEngine::NotifyGameEnded() {
    if (state_ == GameState::kPlayerLost) {
        for (auto* observer : observers_) {
            observer->OnGameOver(GameOverReason::kPlayerLost);
        }
    } else if (state_ == GameState::kQuit) {
        for (auto* observer : observers_) {
            observer->OnGameOver(GameOverReason::kQuit);
        }
    }
}

bool GameEngine::IsGameRunning() const {
    return state_ == GameState::kInProgress;
}

bool GameEngine::IsLevelCleared() const {
    return state_ == GameState::kLevelCleared;
}

GameEngine::GameState GameEngine::state() const { return state_; }
const MapData& GameEngine::map() const { return map_; }
const PositionedRobot& GameEngine::player() const { return player_; }
const std::vector<PositionedRobot>& GameEngine::enemies() const { return enemies_; }
const std::vector<RobotFactory>& GameEngine::factories() const { return factories_; }
const DifficultySettings& GameEngine::difficulty() const { return difficulty_; }
int GameEngine::player_moves_left() const { return players_move_left_; }
int GameEngine::abilities_used_this_turn() const { return abilities_used_this_turn_; }
int GameEngine::current_level_number() const { return current_level_number_; }
void GameEngine::set_current_level_number(int num) { current_level_number_ = num; }
const std::string& GameEngine::last_status_message() const { return last_status_message_; }

bool GameEngine::IsCellVisible(int x, int y) const {
    return visibility_system_.IsVisible(player_.x, player_.y, player_.robot.vision_range(), x, y);
}

bool GameEngine::IsFactoryAt(int x, int y) const {
    for (const auto& factory : factories_) {
        if (factory.Contains(x, y)) return true;
    }
    return false;
}

PositionedRobot* GameEngine::GetEnemyAt(int x, int y) {
    for (auto& enemy : enemies_) {
        if (!enemy.robot.is_dead() && enemy.x == x && enemy.y == y) return &enemy;
    }
    return nullptr;
}

bool GameEngine::IsOccupiedByEnemy(int x, int y) const {
    for (const auto& enemy : enemies_) {
        if (!enemy.robot.is_dead() && enemy.x == x && enemy.y == y) return true;
    }
    return false;
}

bool GameEngine::FactoryTrySpawnEnemy(const RobotFactory& factory) {
    for (int y = factory.top_left_y() - 1; y <= factory.bottom_right_y() + 1; ++y) {
        for (int x = factory.top_left_x() - 1; x <= factory.bottom_right_x() + 1; ++x) {
            if (factory.Contains(x, y)) continue;
            if (map_.is_in_bounds(x, y) && map_.is_cell_passable(x, y) &&
                !(x == player_.x && y == player_.y) && !IsOccupiedByEnemy(x, y)) {
                Robot spawned(true);
                spawned.ApplyDifficultyScaling(
                    difficulty_.enemy_hp_multiplier(),
                    difficulty_.enemy_damage_multiplier(),
                    difficulty_.bonus_enemy_rank() + current_level_number_ - 1);
                enemies_.push_back(PositionedRobot{std::move(spawned), x, y});
                if (logger_) {
                    logger_->Log(LogLevel::kGameInfo, "Factory spawned enemy at (" + std::to_string(x) + ", " + std::to_string(y) + ")");
                }
                return true;
            }
        }
    }
    return false;
}

void GameEngine::ProcessPlayerMove(int dx, int dy) {
    if (!player_.robot.CanMove()) {
        players_move_left_ = 0;
        last_status_message_ = "Cannot move: Slowed!";
        if (logger_) {
            logger_->Log(LogLevel::kGameError, "Player attempted to move while Slowed");
        }
        return;
    }

    int target_x = player_.x + dx;
    int target_y = player_.y + dy;
    if (!map_.is_in_bounds(target_x, target_y)) {
        last_status_message_ = "Cannot move out of bounds!";
        if (logger_) {
            logger_->Log(LogLevel::kGameError, "Player attempted to move out of bounds");
        }
        return;
    }
    if (!map_.is_cell_passable(target_x, target_y)) {
        last_status_message_ = "Path blocked by obstacle!";
        if (logger_) {
            logger_->Log(LogLevel::kGameError, "Player attempted to move onto impassable cell (" + std::to_string(target_x) + ", " + std::to_string(target_y) + ")");
        }
        return;
    }

    PositionedRobot* enemy = GetEnemyAt(target_x, target_y);
    if (enemy != nullptr) {
        player_.robot.Interact(enemy->robot);
        players_move_left_ = 0;
        last_status_message_ = "Attacked enemy for " + std::to_string(player_.robot.attack_dmg()) + " DMG!";
        if (logger_) {
            logger_->Log(LogLevel::kGameInfo, "Player attacked enemy at (" + std::to_string(target_x) + ", " + std::to_string(target_y) + ")");
        }
        return;
    }

    if (players_move_left_ < map_.cell_cost(target_x, target_y)) {
        last_status_message_ = "Not enough move points for terrain!";
        if (logger_) {
            logger_->Log(LogLevel::kGameError, "Player lacked move points for cell (" + std::to_string(target_x) + ", " + std::to_string(target_y) + ")");
        }
        return;
    }

    player_.x = target_x;
    player_.y = target_y;
    players_move_left_ -= map_.cell_cost(target_x, target_y);
    last_status_message_.clear();

    if (logger_) {
        logger_->Log(LogLevel::kGameInfo, "Player moved to (" + std::to_string(player_.x) + ", " + std::to_string(player_.y) + ")");
    }

    map_.get_cell(player_.x, player_.y).ApplyToRobot(player_.robot);
    visibility_system_.UpdateExplored(map_, player_.x, player_.y, player_.robot.vision_range());
}

void GameEngine::ProcessFactoriesTurn() {
    for (auto& factory : factories_) {
        if (factory.Tick()) {
            FactoryTrySpawnEnemy(factory);
        }
    }
}

void GameEngine::CleanDeadEnemies() {
    for (auto it = enemies_.begin(); it != enemies_.end();) {
        if (it->robot.is_dead()) {
            int old_lvl = player_.robot.lvl();
            player_.robot.AddXp(game_constants::kXpForKilling);
            if (logger_) {
                logger_->Log(LogLevel::kGameInfo, "Enemy destroyed (+XP)");
                if (player_.robot.lvl() > old_lvl) {
                    logger_->Log(LogLevel::kGameInfo, "Player reached rank " + std::to_string(player_.robot.lvl()));
                }
            }
            it = enemies_.erase(it);
        } else {
            ++it;
        }
    }
}

void GameEngine::RestoreEnergyAll() {
    player_.robot.RestoreEnergyTurn();
    for (auto& enemy : enemies_) {
        enemy.robot.RestoreEnergyTurn();
    }
}

void GameEngine::CheckEndConditions() {
    if (player_.robot.is_dead()) {
        state_ = GameState::kPlayerLost;
        if (logger_) {
            logger_->Log(LogLevel::kGameInfo, "Player robot destroyed");
        }
    } else if (enemies_.empty()) {
        state_ = GameState::kLevelCleared;
        if (logger_) {
            logger_->Log(LogLevel::kGameInfo, "Level " + std::to_string(current_level_number_) + " cleared");
        }
    }
}

void GameEngine::ApplyRandomTurnStatusIfNeeded() {
    if (!difficulty_.random_status_each_turn()) return;
    LevelGenerator helper;
    static std::random_device rd;
    static std::mt19937 gen(rd());
    auto status = helper.CreateRandomStatus(gen);
    if (logger_) {
        logger_->Log(LogLevel::kGameInfo, "Difficulty modifier applied status: " + status->GetDescription());
    }
    player_.robot.ApplyStatus(std::move(status));
}

void GameEngine::AddStartingAbility(std::unique_ptr<IAbility> ability) {
    if (ability) {
        if (logger_) {
            logger_->Log(LogLevel::kGameInfo, "Selected starting ability: " + ability->GetName());
        }
        player_.robot.AddAbility(std::move(ability));
    }
}

bool GameEngine::ApplyLevelUpChoice(bool learn_new, size_t choice_index) {
    if (!player_.robot.pending_level_up()) return false;

    if (learn_new && player_.robot.abilities().size() < 4) {
        std::vector<AbilityType> available;
        if (!player_.robot.HasAbility(AbilityType::kAroundAttack)) available.push_back(AbilityType::kAroundAttack);
        if (!player_.robot.HasAbility(AbilityType::kRangedAttack)) available.push_back(AbilityType::kRangedAttack);
        if (!player_.robot.HasAbility(AbilityType::kHeal)) available.push_back(AbilityType::kHeal);
        if (!player_.robot.HasAbility(AbilityType::kTeleport)) available.push_back(AbilityType::kTeleport);

        if (choice_index < available.size()) {
            std::unique_ptr<IAbility> created;
            switch (available[choice_index]) {
                case AbilityType::kAroundAttack:
                    created = std::make_unique<AroundAttackAbility>();
                    break;
                case AbilityType::kRangedAttack:
                    created = std::make_unique<RangedAttackAbility>();
                    break;
                case AbilityType::kHeal:
                    created = std::make_unique<HealAbility>();
                    break;
                case AbilityType::kTeleport:
                    created = std::make_unique<TeleportAbility>();
                    break;
            }
            if (created) {
                if (logger_) {
                    logger_->Log(LogLevel::kGameInfo, "Learned new ability: " + created->GetName());
                }
                player_.robot.AddAbility(std::move(created));
            }
        }
    } else if (!difficulty_.no_ability_upgrade_on_levelup()) {
        IAbility* ab = player_.robot.GetAbility(choice_index);
        if (ab) {
            ab->Upgrade();
            if (logger_) {
                logger_->Log(LogLevel::kGameInfo, "Upgraded ability: " + ab->GetName());
            }
        }
    } else {
        player_.robot.GrantFlatUpgradeOnLevelUp();
        if (logger_) {
            logger_->Log(LogLevel::kGameInfo, "Ability upgrade blocked by modifier; granted flat stat bonus");
        }
    }

    player_.robot.ResetPendingLevelUp();
    NotifyStateChanged();
    return true;
}

bool GameEngine::CastPlayerAbility(size_t ability_index, int target_x, int target_y) {
    if (state_ != GameState::kInProgress) return false;

    if (difficulty_.single_ability_per_turn() && abilities_used_this_turn_ >= 1) {
        last_status_message_ = "Difficulty modifier: only 1 ability per turn!";
        if (logger_) {
            logger_->Log(LogLevel::kGameError, "Ability blocked by single-ability-per-turn modifier");
        }
        NotifyStateChanged();
        return false;
    }

    IAbility* ability = player_.robot.GetAbility(ability_index);
    if (!ability) {
        last_status_message_ = "Invalid ability slot!";
        if (logger_) {
            logger_->Log(LogLevel::kGameError, "Player selected empty ability slot");
        }
        NotifyStateChanged();
        return false;
    }

    std::string ability_name = ability->GetName();
    bool executed = ability->Execute(*this, player_.robot, target_x, target_y);
    if (executed) {
        ++abilities_used_this_turn_;
        last_status_message_ = "Used " + ability_name + "!";
        if (logger_) {
            logger_->Log(LogLevel::kGameInfo, "Player cast " + ability_name + " at (" + std::to_string(target_x) + ", " + std::to_string(target_y) + ")");
        }
        CleanDeadEnemies();
        CheckEndConditions();
        NotifyStateChanged();
        if (state_ == GameState::kPlayerLost || state_ == GameState::kQuit) {
            NotifyGameEnded();
        }
    } else {
        last_status_message_ = "Ability failed: Overload, low energy, or invalid target!";
        if (logger_) {
            logger_->Log(LogLevel::kGameError, "Failed to cast " + ability_name);
        }
        NotifyStateChanged();
    }
    return executed;
}

bool GameEngine::UsePlayerItem(size_t item_index) {
    if (state_ != GameState::kInProgress) return false;
    Inventory* inv = player_.robot.inventory();
    if (!inv || item_index >= inv->size()) {
        last_status_message_ = "Invalid item slot!";
        if (logger_) {
            logger_->Log(LogLevel::kGameError, "Player selected invalid inventory slot");
        }
        NotifyStateChanged();
        return false;
    }

    std::string item_name = inv->items()[item_index]->GetName();
    if (inv->UseItem(item_index, player_.robot)) {
        last_status_message_ = "Used item: " + item_name;
        if (logger_) {
            logger_->Log(LogLevel::kGameInfo, "Player used item: " + item_name);
        }
        NotifyStateChanged();
        return true;
    }

    last_status_message_ = "Cannot use item right now (stat already full)!";
    if (logger_) {
        logger_->Log(LogLevel::kGameError, "Item usage had no effect: " + item_name);
    }
    NotifyStateChanged();
    return false;
}

void GameEngine::LoadNextLevel(LevelData&& next_level) {
    map_ = std::move(next_level.map);
    player_.x = next_level.player.x;
    player_.y = next_level.player.y;
    player_.robot.PrepareForNextLevel(difficulty_.keep_statuses_between_levels());
    enemies_ = std::move(next_level.enemies);
    factories_ = std::move(next_level.factories);
    state_ = GameState::kInProgress;
    players_move_left_ = player_.robot.speed();
    abilities_used_this_turn_ = 0;
    last_status_message_ = "Entered Level " + std::to_string(current_level_number_);
    visibility_system_.UpdateExplored(map_, player_.x, player_.y, player_.robot.vision_range());
    if (logger_) {
        logger_->Log(LogLevel::kGameInfo, "Transitioned to level " + std::to_string(current_level_number_));
    }
}

void GameEngine::RestoreFromSave(MapData&& map,
                                 PositionedRobot&& player,
                                 std::vector<PositionedRobot>&& enemies,
                                 std::vector<RobotFactory>&& factories,
                                 const DifficultySettings& difficulty,
                                 int player_moves_left,
                                 int abilities_used_this_turn,
                                 int current_level_number) {
    map_ = std::move(map);
    player_ = std::move(player);
    enemies_ = std::move(enemies);
    factories_ = std::move(factories);
    difficulty_ = difficulty;
    players_move_left_ = std::max(0, player_moves_left);
    abilities_used_this_turn_ = std::max(0, abilities_used_this_turn);
    current_level_number_ = std::max(1, current_level_number);
    state_ = GameState::kInProgress;
    last_status_message_ = "Game loaded successfully!";
    visibility_system_.UpdateExplored(map_, player_.x, player_.y, player_.robot.vision_range());
}

bool GameEngine::IsCellFreeAndPassable(int x, int y) const {
    if (!map_.is_in_bounds(x, y) || !map_.is_cell_passable(x, y)) return false;
    if (player_.x == x && player_.y == y) return false;
    if (IsOccupiedByEnemy(x, y)) return false;
    return true;
}

void GameEngine::MoveRobot(Robot& robot, int target_x, int target_y) {
    if (&robot == &player_.robot) {
        player_.x = target_x;
        player_.y = target_y;
        map_.get_cell(player_.x, player_.y).ApplyToRobot(player_.robot);
        visibility_system_.UpdateExplored(map_, player_.x, player_.y, player_.robot.vision_range());
    } else {
        for (auto& enemy : enemies_) {
            if (&enemy.robot == &robot) {
                enemy.x = target_x;
                enemy.y = target_y;
                map_.get_cell(enemy.x, enemy.y).ApplyToRobot(enemy.robot);
                break;
            }
        }
    }
}

std::vector<PositionedRobot*> GameEngine::GetRobotsInRadius(int center_x, int center_y, int radius) {
    std::vector<PositionedRobot*> result;
    if (std::max(std::abs(player_.x - center_x), std::abs(player_.y - center_y)) <= radius) {
        result.push_back(&player_);
    }
    for (auto& enemy : enemies_) {
        if (!enemy.robot.is_dead()) {
            if (std::max(std::abs(enemy.x - center_x), std::abs(enemy.y - center_y)) <= radius) {
                result.push_back(&enemy);
            }
        }
    }
    return result;
}

PositionedRobot* GameEngine::GetRobotAt(int x, int y) {
    if (player_.x == x && player_.y == y) return &player_;
    return GetEnemyAt(x, y);
}

bool GameEngine::GetRobotCoords(const Robot& robot, int& out_x, int& out_y) const {
    if (&robot == &player_.robot) {
        out_x = player_.x;
        out_y = player_.y;
        return true;
    }
    for (const auto& enemy : enemies_) {
        if (&enemy.robot == &robot) {
            out_x = enemy.x;
            out_y = enemy.y;
            return true;
        }
    }
    return false;
}

void GameEngine::Step(Command command) {
    if (state_ != GameState::kInProgress) return;

    switch (command) {
        case Command::kMoveUp:
            ProcessPlayerMove(game_constants::kNoGridMovement, -game_constants::kGridStep);
            break;
        case Command::kMoveDown:
            ProcessPlayerMove(game_constants::kNoGridMovement, game_constants::kGridStep);
            break;
        case Command::kMoveLeft:
            ProcessPlayerMove(-game_constants::kGridStep, game_constants::kNoGridMovement);
            break;
        case Command::kMoveRight:
            ProcessPlayerMove(game_constants::kGridStep, game_constants::kNoGridMovement);
            break;
        case Command::kSkipTurn:
            players_move_left_ = 0;
            last_status_message_ = "Turn skipped.";
            if (logger_) {
                logger_->Log(LogLevel::kGameInfo, "Player skipped remaining steps");
            }
            break;
        case Command::kQuit:
            state_ = GameState::kQuit;
            NotifyGameEnded();
            return;
        default:
            return;
    }

    CleanDeadEnemies();
    CheckEndConditions();
    if (state_ != GameState::kInProgress) {
        NotifyStateChanged();
        NotifyGameEnded();
        return;
    }

    if (players_move_left_ > 0) {
        NotifyStateChanged();
        return;
    }

    enemy_controller_.ProcessTurn(enemies_, player_, map_, *this, logger_);
    ProcessFactoriesTurn();

    player_.robot.ProcessStatusesTurn();
    for (auto& enemy : enemies_) {
        enemy.robot.ProcessStatusesTurn();
    }
    ApplyRandomTurnStatusIfNeeded();

    CleanDeadEnemies();
    CheckEndConditions();

    if (state_ != GameState::kInProgress) {
        NotifyStateChanged();
        NotifyGameEnded();
        return;
    }

    RestoreEnergyAll();
    players_move_left_ = player_.robot.speed();
    abilities_used_this_turn_ = 0;
    player_.robot.AddHp(game_constants::kDefaultValueToHealPlayer);

    NotifyStateChanged();
}