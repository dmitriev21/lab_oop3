#pragma once
#include <string>
#include <iostream>
#include "i_game_observer.h"
#include "render_mode.h"
#include "standard_render_config.h"
#include "game_engine.h"
#include "constants.h"

template <typename RenderConfigPolicy = StandardRenderConfig>
class Visualizer : public IGameObserver {
public:
    Visualizer() = default;

    void CycleRenderMode() {
        switch (render_mode_) {
            case RenderMode::kStandard:
                render_mode_ = RenderMode::kHighlightEnemies;
                break;
            case RenderMode::kHighlightEnemies:
                render_mode_ = RenderMode::kHighlightImpassable;
                break;
            case RenderMode::kHighlightImpassable:
                render_mode_ = RenderMode::kHighlightStatuses;
                break;
            case RenderMode::kHighlightStatuses:
            default:
                render_mode_ = RenderMode::kStandard;
                break;
        }
    }

    RenderMode render_mode() const {
        return render_mode_;
    }

    void OnTurnFinished(const GameEngine& engine) override {
        std::cout << "\033[H\033[J";
        const auto& map = engine.map();
        const auto& player = engine.player();
        const auto& enemies = engine.enemies();

        std::cout << "=== LEVEL " << engine.current_level_number()
                  << " | DIFFICULTY: " << engine.difficulty().GetSummary() << " ===\n";
        std::cout << "--- [VIEW MODE: ";
        switch (render_mode_) {
            case RenderMode::kStandard:
                std::cout << "Standard";
                break;
            case RenderMode::kHighlightEnemies:
                std::cout << "\033[1;31mHIGHLIGHT ENEMIES\033[0m";
                break;
            case RenderMode::kHighlightImpassable:
                std::cout << "\033[1;33mHIGHLIGHT IMPASSABLE\033[0m";
                break;
            case RenderMode::kHighlightStatuses:
                std::cout << "\033[1;35mHIGHLIGHT STATUS CELLS\033[0m";
                break;
        }
        std::cout << " ('m' to switch)] ---\n";

        for (int y = 0; y < map.height(); ++y) {
            for (int x = 0; x < map.width(); ++x) {
                if (!map.get_cell(x, y).is_explored()) {
                    std::cout << ' ';
                    continue;
                }

                if (player.x == x && player.y == y) {
                    PrintVisual(config_.GetEntityVisual("player", render_mode_));
                    continue;
                }

                if (engine.IsFactoryAt(x, y)) {
                    PrintVisual(config_.GetEntityVisual("factory", render_mode_));
                    continue;
                }

                bool is_enemy = false;
                if (engine.IsCellVisible(x, y)) {
                    for (const auto& enemy : enemies) {
                        if (enemy.x == x && enemy.y == y) {
                            PrintVisual(config_.GetEntityVisual("enemy", render_mode_));
                            is_enemy = true;
                            break;
                        }
                    }
                }
                if (is_enemy) continue;

                const auto& cell = map.get_cell(x, y);
                if (render_mode_ == RenderMode::kHighlightStatuses && !cell.statuses().empty()) {
                    PrintVisual(config_.GetEntityVisual("status_cell", render_mode_));
                    continue;
                }

                if (cell.is_passable()) {
                    if (cell.move_cost() == game_constants::kDefaultSwampCost) {
                        PrintVisual(config_.GetEntityVisual("swamp", render_mode_));
                    } else {
                        PrintVisual(config_.GetEntityVisual("floor", render_mode_));
                    }
                } else {
                    PrintVisual(config_.GetEntityVisual("wall", render_mode_));
                }
            }
            std::cout << '\n';
        }

        std::cout << "=============== STATS ===============\n";
        std::cout << "Pos:     (" << player.x << ", " << player.y << ") | Rank: " << player.robot.lvl() << '\n';
        std::cout << "HP:      " << player.robot.current_hp() << '/' << player.robot.max_hp() << '\n';
        std::cout << "Energy:  " << player.robot.current_energy() << '/' << player.robot.max_energy() << '\n';
        std::cout << "XP:      " << player.robot.current_xp() << '/' << player.robot.new_lvl_xp() << '\n';
        std::cout << "DMG:     " << player.robot.attack_dmg() << '\n';
        std::cout << "Speed:   " << player.robot.speed() << " (Steps left: " << engine.player_moves_left() << ")\n";

        std::cout << "Statuses: ";
        const auto& statuses = player.robot.statuses();
        if (statuses.empty()) {
            std::cout << "None\n";
        } else {
            for (const auto& st : statuses) {
                std::cout << '[' << st->GetDescription() << "] ";
            }
            std::cout << '\n';
        }

        std::cout << "Abilities: ";
        const auto& abilities = player.robot.abilities();
        for (size_t i = 0; i < abilities.size(); ++i) {
            std::cout << '[' << (i + 1) << ": " << abilities[i]->GetName()
                      << " (" << abilities[i]->GetEnergyCost() << " EN)] ";
        }
        std::cout << '\n';

        std::cout << "Inventory: ";
        if (player.robot.inventory() && player.robot.inventory()->size() > 0) {
            const auto& items = player.robot.inventory()->items();
            for (size_t i = 0; i < items.size(); ++i) {
                std::cout << '[' << (i + 1) << ": " << items[i]->GetName() << "] ";
            }
            std::cout << '\n';
        } else {
            std::cout << "Empty\n";
        }

        if (!engine.last_status_message().empty()) {
            std::cout << "Event:   " << engine.last_status_message() << '\n';
        }
        std::cout << "=====================================\n";
        std::cout << "[Controls]: WASD-Move, Space-Wait, 1..4-Ability, U-Item, M-Mode, K-Save, L-Load, O-Menu, Q-Quit\n";
    }

    void OnGameOver(GameOverReason reason) override {
        switch (reason) {
            case GameOverReason::kPlayerWon:
                std::cout << "\033[1;32mVictory! All levels completed!\033[0m\n";
                break;
            case GameOverReason::kPlayerLost:
                std::cout << "\033[1;31mGame over! Your robot has been destroyed!\033[0m\n";
                break;
            case GameOverReason::kExitedToMenu:
                std::cout << "Returning to menu...\n";
                break;
            case GameOverReason::kQuit:
                std::cout << "Game exited!\n";
                break;
        }
    }

private:
    RenderMode render_mode_ = RenderMode::kStandard;
    RenderConfigPolicy config_;

    void PrintVisual(const EntityVisual& visual) const {
        std::cout << visual.color_code << visual.symbol << "\033[0m";
    }
};