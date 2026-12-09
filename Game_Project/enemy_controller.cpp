#include "enemy_controller.h"
#include "i_game_context.h"
#include "i_logger.h"
#include "ability.h"
#include "constants.h"
#include <cstdlib>
#include <algorithm>

void EnemyController::TryCastEnemyAbilities(PositionedRobot& enemy,
                                            const PositionedRobot& player,
                                            IGameContext& context,
                                            ILogger* logger) {
    for (const auto& ability : enemy.robot.abilities()) {
        if (!ability) continue;

        if (ability->GetType() == AbilityType::kHeal) {
            while (enemy.robot.current_hp() < enemy.robot.max_hp() &&
                   enemy.robot.current_energy() >= ability->GetEnergyCost() &&
                   enemy.robot.CanUseAbility()) {
                if (ability->Execute(context, enemy.robot, enemy.x, enemy.y) && logger) {
                    logger->Log(LogLevel::kGameInfo, "Enemy used Heal at (" + std::to_string(enemy.x) + ", " + std::to_string(enemy.y) + ")");
                }
            }
        }

        if (ability->GetType() == AbilityType::kTeleport) {
            int current_dist = std::abs(enemy.x - player.x) + std::abs(enemy.y - player.y);
            while (current_dist > 2 &&
                   enemy.robot.current_energy() >= ability->GetEnergyCost() &&
                   enemy.robot.CanUseAbility()) {
                int best_x = enemy.x;
                int best_y = enemy.y;
                int min_dist = current_dist;

                for (int dy = -5; dy <= 5; ++dy) {
                    for (int dx = -5; dx <= 5; ++dx) {
                        int tx = enemy.x + dx;
                        int ty = enemy.y + dy;
                        if (context.IsCellFreeAndPassable(tx, ty)) {
                            int dist_to_player = std::abs(tx - player.x) + std::abs(ty - player.y);
                            if (dist_to_player < min_dist) {
                                min_dist = dist_to_player;
                                best_x = tx;
                                best_y = ty;
                            }
                        }
                    }
                }

                if (best_x != enemy.x || best_y != enemy.y) {
                    if (ability->Execute(context, enemy.robot, best_x, best_y) && logger) {
                        logger->Log(LogLevel::kGameInfo, "Enemy teleported to (" + std::to_string(best_x) + ", " + std::to_string(best_y) + ")");
                    }
                    current_dist = min_dist;
                } else {
                    break;
                }
            }
        }
    }
}

void EnemyController::ProcessTurn(std::vector<PositionedRobot>& enemies,
                                  PositionedRobot& player,
                                  MapData& map,
                                  IGameContext& context,
                                  ILogger* logger) {
    for (auto& enemy : enemies) {
        if (enemy.robot.is_dead()) continue;

        TryCastEnemyAbilities(enemy, player, context, logger);

        if (!enemy.robot.CanMove()) continue;
        int moves_left = enemy.robot.speed();

        while (moves_left > 0) {
            int dist_x = player.x - enemy.x;
            int dist_y = player.y - enemy.y;

            if (std::abs(dist_x) + std::abs(dist_y) == 1) {
                enemy.robot.Interact(player.robot);
                if (logger) {
                    logger->Log(LogLevel::kGameInfo, "Enemy attacked player for " + std::to_string(enemy.robot.attack_dmg()) + " DMG");
                }
                break;
            }

            int target_x = enemy.x;
            int target_y = enemy.y;

            if (std::abs(dist_x) >= std::abs(dist_y) && dist_x != 0) {
                target_x = enemy.x + (dist_x > 0 ? game_constants::kGridStep : -game_constants::kGridStep);
                if (!map.is_cell_passable(target_x, target_y) || IsOccupiedByEnemy(enemies, target_x, target_y)) {
                    target_x = enemy.x;
                    if (dist_y != 0) target_y = enemy.y + (dist_y > 0 ? game_constants::kGridStep : -game_constants::kGridStep);
                }
            } else if (dist_y != 0) {
                target_y = enemy.y + (dist_y > 0 ? game_constants::kGridStep : -game_constants::kGridStep);
                if (!map.is_cell_passable(target_x, target_y) || IsOccupiedByEnemy(enemies, target_x, target_y)) {
                    target_y = enemy.y;
                    if (dist_x != 0) target_x = enemy.x + (dist_x > 0 ? game_constants::kGridStep : -game_constants::kGridStep);
                }
            }

            if (map.cell_cost(target_x, target_y) > moves_left) {
                break;
            }

            if ((target_x != player.x || target_y != player.y) &&
                map.is_cell_passable(target_x, target_y) &&
                !IsOccupiedByEnemy(enemies, target_x, target_y)) {
                enemy.x = target_x;
                enemy.y = target_y;
                map.get_cell(enemy.x, enemy.y).ApplyToRobot(enemy.robot);
                moves_left -= map.cell_cost(target_x, target_y);
            } else {
                break;
            }
        }
    }
}

bool EnemyController::IsOccupiedByEnemy(const std::vector<PositionedRobot>& enemies, int x, int y) const {
    for (const auto& enemy : enemies) {
        if (!enemy.robot.is_dead() && enemy.x == x && enemy.y == y) return true;
    }
    return false;
}