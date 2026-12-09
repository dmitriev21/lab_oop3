#pragma once
#include <memory>
#include <iostream>
#include <string>
#include <unistd.h>
#include "game_engine.h"
#include "visualizer.h"
#include "file_logger.h"
#include "input_handler.h"
#include "save_manager.h"
#include "difficulty_settings.h"
#include "around_attack_ability.h"
#include "ranged_attack_ability.h"
#include "heal_ability.h"
#include "teleport_ability.h"
#include "constants.h"
#include "single_file_log_policy.h"

template <typename LevelStrategy,
          typename RenderPolicy = StandardRenderConfig,
          typename LogStoragePolicy = SingleFileLogPolicy>
class Game {
public:
    explicit Game(int log_mask = 0) : logger_(log_mask) {
        std::string warning;
        if (!input_handler_.LoadBindings(game_constants::kControlsConfigFile, &logger_, warning)) {
            startup_warning_ = warning;
        }
    }

    void Run() {
        logger_.Log(LogLevel::kProgramInfo, "Application started in mode: " + strategy_.GetModeName());
        bool app_running = true;

        while (app_running) {
            std::cout << "\033[H\033[J";
            std::cout << "===========================================\n";
            std::cout << "  ROBOT ARENA - " << strategy_.GetModeName() << '\n';
            std::cout << "===========================================\n";
            if (!startup_warning_.empty()) {
                std::cout << "\033[1;33m[WARNING]: " << startup_warning_ << "\033[0m\n";
            }
            std::cout << "1. New Game\n";
            std::cout << "2. Load Game (" << game_constants::kDefaultSaveFile << ")\n";
            std::cout << "3. Exit\n";
            std::cout << "Select option: ";

            int menu_choice = 0;
            if (!(std::cin >> menu_choice)) {
                std::cin.clear();
                std::string dummy;
                std::getline(std::cin, dummy);
                continue;
            }
            std::string dummy;
            std::getline(std::cin, dummy);

            if (menu_choice == 3) {
                logger_.Log(LogLevel::kProgramInfo, "User exited from main menu");
                app_running = false;
                break;
            }

            if (menu_choice == 2) {
                if (!StartFromSavedGame()) {
                    std::cout << "\033[1;31m[ERROR]: Unable to load save file! Press any key...\033[0m";
                    WaitKey();
                    continue;
                }
            } else if (menu_choice == 1) {
                if (!StartNewGame()) {
                    continue;
                }
            } else {
                continue;
            }

            RunActiveSession();
        }
    }

private:
    LevelStrategy strategy_;
    Visualizer<RenderPolicy> visualizer_;
    FileLogger<LogStoragePolicy> logger_;
    InputHandler input_handler_;
    SaveManager save_manager_;
    std::unique_ptr<GameEngine> engine_;
    int current_level_index_ = 0;
    std::string startup_warning_;

    void WaitKey() const {
        char c = 0;
        if (read(STDIN_FILENO, &c, 1) < 0) {
            return;
        }
    }

    DifficultySettings PromptDifficulty() const {
        std::cout << "\nSelect Difficulty:\n";
        std::cout << "1. Easy (1 random modifier)\n";
        std::cout << "2. Normal (2 random modifiers)\n";
        std::cout << "3. Hard (3 random modifiers)\n";
        std::cout << "Choice (1-3): ";

        int diff_choice = 2;
        if (!(std::cin >> diff_choice) || diff_choice < 1 || diff_choice > 3) {
            std::cin.clear();
            diff_choice = 2;
        }
        std::string dummy;
        std::getline(std::cin, dummy);

        DifficultyLevel level = DifficultyLevel::kNormal;
        if (diff_choice == 1) level = DifficultyLevel::kEasy;
        else if (diff_choice == 3) level = DifficultyLevel::kHard;

        return DifficultySettings(level, true);
    }

    std::unique_ptr<IAbility> PromptStartingAbility() const {
        std::cout << "\nChoose Starting Ability:\n";
        std::cout << "1. Around Attack (Inflicts Overload)\n";
        std::cout << "2. Ranged Attack (Inflicts Burn)\n";
        std::cout << "3. Heal (Overheal becomes Shield)\n";
        std::cout << "4. Teleport (Blink to empty tile)\n";
        std::cout << "Choice (1-4): ";

        int choice = 1;
        if (!(std::cin >> choice) || choice < 1 || choice > 4) {
            std::cin.clear();
            choice = 1;
        }
        std::string dummy;
        std::getline(std::cin, dummy);

        switch (choice) {
            case 2:
                return std::make_unique<RangedAttackAbility>();
            case 3:
                return std::make_unique<HealAbility>();
            case 4:
                return std::make_unique<TeleportAbility>();
            case 1:
            default:
                return std::make_unique<AroundAttackAbility>();
        }
    }

    bool StartNewGame() {
        DifficultySettings diff = PromptDifficulty();
        current_level_index_ = 0;
        LevelData first_level = strategy_.CreateLevel(current_level_index_, diff);
        if (!first_level.valid) {
            logger_.Log(LogLevel::kProgramError, "Failed to initialize first level");
            return false;
        }

        engine_ = std::make_unique<GameEngine>(std::move(first_level), diff, &logger_);
        engine_->AddObserver(&visualizer_);
        engine_->set_current_level_number(1);
        engine_->AddStartingAbility(PromptStartingAbility());
        logger_.Log(LogLevel::kProgramInfo, "Started new game (" + diff.GetSummary() + ")");
        return true;
    }

    bool StartFromSavedGame() {
        DifficultySettings dummy_diff(DifficultyLevel::kNormal, false);
        LevelData dummy_data;
        auto candidate = std::make_unique<GameEngine>(std::move(dummy_data), dummy_diff, &logger_);
        candidate->AddObserver(&visualizer_);

        int loaded_index = 0;
        if (!save_manager_.LoadFromFile(game_constants::kDefaultSaveFile, *candidate, loaded_index, &logger_)) {
            return false;
        }

        current_level_index_ = loaded_index;
        engine_ = std::move(candidate);
        return true;
    }

    void HandleLevelUp() {
        const auto& player = engine_->player().robot;
        std::cout << "\n\033[1;33m>>> LEVEL UP! Rank " << player.lvl() << " reached! <<<\033[0m\n";

        bool can_learn_new = (player.abilities().size() < 4);
        bool can_upgrade = !engine_->difficulty().no_ability_upgrade_on_levelup();

        if (!can_learn_new && !can_upgrade) {
            std::cout << "All abilities learned and upgrades disabled by modifier! Applying stat bonus...\n";
            engine_->ApplyLevelUpChoice(false, 0);
            return;
        }

        int action = 1;
        if (can_learn_new && can_upgrade) {
            std::cout << "1. Upgrade an existing ability\n";
            std::cout << "2. Learn a new ability\n";
            std::cout << "Select action: ";
            if (!(std::cin >> action)) {
                std::cin.clear();
                action = 1;
            }
            std::string dummy;
            std::getline(std::cin, dummy);
        } else if (can_learn_new) {
            action = 2;
        } else {
            action = 1;
        }

        if (action == 2 && can_learn_new) {
            std::cout << "Available new abilities:\n";
            std::vector<std::string> names;
            if (!player.HasAbility(AbilityType::kAroundAttack)) names.push_back("Around Attack");
            if (!player.HasAbility(AbilityType::kRangedAttack)) names.push_back("Ranged Attack");
            if (!player.HasAbility(AbilityType::kHeal)) names.push_back("Heal");
            if (!player.HasAbility(AbilityType::kTeleport)) names.push_back("Teleport");

            for (size_t i = 0; i < names.size(); ++i) {
                std::cout << (i + 1) << ". " << names[i] << '\n';
            }
            std::cout << "Select ability: ";
            size_t idx = 1;
            if (!(std::cin >> idx) || idx < 1 || idx > names.size()) {
                std::cin.clear();
                idx = 1;
            }
            std::string dummy;
            std::getline(std::cin, dummy);
            engine_->ApplyLevelUpChoice(true, idx - 1);
        } else {
            std::cout << "Select ability to upgrade:\n";
            for (size_t i = 0; i < player.abilities().size(); ++i) {
                std::cout << (i + 1) << ". " << player.abilities()[i]->GetName() << '\n';
            }
            std::cout << "Select: ";
            size_t idx = 1;
            if (!(std::cin >> idx) || idx < 1 || idx > player.abilities().size()) {
                std::cin.clear();
                idx = 1;
            }
            std::string dummy;
            std::getline(std::cin, dummy);
            engine_->ApplyLevelUpChoice(false, idx - 1);
        }
    }

    void HandleCastAbility(size_t index) {
        const auto& abilities = engine_->player().robot.abilities();
        if (index >= abilities.size()) {
            engine_->CastPlayerAbility(index, 0, 0);
            return;
        }

        AbilityType type = abilities[index]->GetType();
        int target_x = 0;
        int target_y = 0;
        if (type == AbilityType::kTeleport || type == AbilityType::kRangedAttack) {
            std::cout << "Enter target coordinates (X Y): ";
            if (!(std::cin >> target_x >> target_y)) {
                std::cin.clear();
                std::string dummy;
                std::getline(std::cin, dummy);
                engine_->RequestRender();
                return;
            }
            std::string dummy;
            std::getline(std::cin, dummy);
        }

        engine_->CastPlayerAbility(index, target_x, target_y);
    }

    void HandleUseItem() {
        const auto* inv = engine_->player().robot.inventory();
        if (!inv || inv->size() == 0) {
            engine_->UsePlayerItem(0);
            return;
        }

        std::cout << "Select item slot (1.." << inv->size() << "): ";
        size_t idx = 1;
        if (!(std::cin >> idx) || idx < 1 || idx > inv->size()) {
            std::cin.clear();
            std::string dummy;
            std::getline(std::cin, dummy);
            engine_->RequestRender();
            return;
        }
        std::string dummy;
        std::getline(std::cin, dummy);
        engine_->UsePlayerItem(idx - 1);
    }

    void RunActiveSession() {
        engine_->RequestRender();

        while (true) {
            if (engine_->player().robot.pending_level_up()) {
                HandleLevelUp();
            }

            if (engine_->IsLevelCleared()) {
                int next_index = current_level_index_ + 1;
                if (strategy_.HasNextLevel(next_index)) {
                    current_level_index_ = next_index;
                    LevelData next_data = strategy_.CreateLevel(current_level_index_, engine_->difficulty());
                    if (!next_data.valid) {
                        logger_.Log(LogLevel::kProgramError, "Failed to create next level");
                        visualizer_.OnGameOver(GameOverReason::kPlayerWon);
                        WaitKey();
                        break;
                    }
                    engine_->set_current_level_number(current_level_index_ + 1);
                    engine_->LoadNextLevel(std::move(next_data));
                    engine_->RequestRender();
                    continue;
                } else {
                    logger_.Log(LogLevel::kGameInfo, "Campaign completed! Player won.");
                    visualizer_.OnGameOver(GameOverReason::kPlayerWon);
                    WaitKey();
                    break;
                }
            }

            if (!engine_->IsGameRunning()) {
                WaitKey();
                break;
            }

            Command cmd = input_handler_.ReadCommand();
            if (cmd == Command::kOpenMenu) {
                logger_.Log(LogLevel::kProgramInfo, "Player returned to main menu");
                visualizer_.OnGameOver(GameOverReason::kExitedToMenu);
                break;
            }
            if (cmd == Command::kSaveGame) {
                if (save_manager_.SaveToFile(game_constants::kDefaultSaveFile, *engine_, current_level_index_, &logger_)) {
                    std::cout << "\033[1;32m[Game Saved!]\033[0m\n";
                } else {
                    std::cout << "\033[1;31m[Save Failed!]\033[0m\n";
                }
                continue;
            }
            if (cmd == Command::kLoadGame) {
                int loaded_index = current_level_index_;
                if (save_manager_.LoadFromFile(game_constants::kDefaultSaveFile, *engine_, loaded_index, &logger_)) {
                    current_level_index_ = loaded_index;
                    engine_->RequestRender();
                } else {
                    std::cout << "\033[1;31m[Load Failed! State preserved.]\033[0m\n";
                }
                continue;
            }

            switch (cmd) {
                case Command::kToggleRenderMode:
                    visualizer_.CycleRenderMode();
                    engine_->RequestRender();
                    break;
                case Command::kCastAbility1:
                    HandleCastAbility(0);
                    break;
                case Command::kCastAbility2:
                    HandleCastAbility(1);
                    break;
                case Command::kCastAbility3:
                    HandleCastAbility(2);
                    break;
                case Command::kCastAbility4:
                    HandleCastAbility(3);
                    break;
                case Command::kUseItem:
                    HandleUseItem();
                    break;
                default:
                    engine_->Step(cmd);
                    break;
            }
        }
    }
};