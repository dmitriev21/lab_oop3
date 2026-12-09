#include "game_launcher.h"
#include "game.h"
#include "fixed_level_strategy.h"
#include "random_level_strategy.h"
#include "endless_level_strategy.h"
#include "standard_render_config.h"
#include "file_render_config.h"
#include "single_file_log_policy.h"
#include "split_file_log_policy.h"
#include <iostream>
#include <string>

int GameLauncher::PromptLogMask() const {
    std::cout << "\nConfigure Logging Levels (enter digits to enable, 0 for None):\n";
    std::cout << "1 - Program Info | 2 - Game Info | 3 - Program Errors | 4 - Game Errors\n";
    std::cout << "Example '1234' enables all, '34' enables only errors, '0' disables logging: ";

    std::string input;
    if (!(std::cin >> input)) {
        std::cin.clear();
        return 0;
    }

    int mask = 0;
    for (char c : input) {
        if (c == '1') mask |= static_cast<int>(LogLevel::kProgramInfo);
        else if (c == '2') mask |= static_cast<int>(LogLevel::kGameInfo);
        else if (c == '3') mask |= static_cast<int>(LogLevel::kProgramError);
        else if (c == '4') mask |= static_cast<int>(LogLevel::kGameError);
    }
    return mask;
}

void GameLauncher::Run() {
    std::cout << "\033[H\033[J";
    std::cout << "===========================================\n";
    std::cout << "         TEMPLATE CONFIGURATION            \n";
    std::cout << "===========================================\n";
    std::cout << "Select Level Generation Strategy:\n";
    std::cout << "1. Fixed Levels (from levels.cfg)\n";
    std::cout << "2. Random Levels (3 progressive levels)\n";
    std::cout << "3. Endless Mode (infinite progressive levels)\n";
    std::cout << "Choice (1-3): ";

    int mode_choice = 2;
    if (!(std::cin >> mode_choice) || mode_choice < 1 || mode_choice > 3) {
        std::cin.clear();
        mode_choice = 2;
    }

    std::cout << "\nSelect Visualization Template:\n";
    std::cout << "1. Standard CLI Visualization\n";
    std::cout << "2. File-Configurable Visualization (visual.cfg)\n";
    std::cout << "Choice (1-2): ";

    int vis_choice = 1;
    if (!(std::cin >> vis_choice) || vis_choice < 1 || vis_choice > 2) {
        std::cin.clear();
        vis_choice = 1;
    }

    std::cout << "\nSelect Log Output Template:\n";
    std::cout << "1. Single Log File (game.log)\n";
    std::cout << "2. Split Files (game_info.log & game_errors.log)\n";
    std::cout << "Choice (1-2): ";

    int log_file_choice = 1;
    if (!(std::cin >> log_file_choice) || log_file_choice < 1 || log_file_choice > 2) {
        std::cin.clear();
        log_file_choice = 1;
    }

    int log_mask = PromptLogMask();

    if (mode_choice == 1) {
        if (vis_choice == 1 && log_file_choice == 1) {
            Game<FixedLevelStrategy, StandardRenderConfig, SingleFileLogPolicy> game(log_mask);
            game.Run();
        } else if (vis_choice == 1 && log_file_choice == 2) {
            Game<FixedLevelStrategy, StandardRenderConfig, SplitFileLogPolicy> game(log_mask);
            game.Run();
        } else if (vis_choice == 2 && log_file_choice == 1) {
            Game<FixedLevelStrategy, FileRenderConfig, SingleFileLogPolicy> game(log_mask);
            game.Run();
        } else {
            Game<FixedLevelStrategy, FileRenderConfig, SplitFileLogPolicy> game(log_mask);
            game.Run();
        }
    } else if (mode_choice == 2) {
        if (vis_choice == 1 && log_file_choice == 1) {
            Game<RandomLevelStrategy<3>, StandardRenderConfig, SingleFileLogPolicy> game(log_mask);
            game.Run();
        } else if (vis_choice == 1 && log_file_choice == 2) {
            Game<RandomLevelStrategy<3>, StandardRenderConfig, SplitFileLogPolicy> game(log_mask);
            game.Run();
        } else if (vis_choice == 2 && log_file_choice == 1) {
            Game<RandomLevelStrategy<3>, FileRenderConfig, SingleFileLogPolicy> game(log_mask);
            game.Run();
        } else {
            Game<RandomLevelStrategy<3>, FileRenderConfig, SplitFileLogPolicy> game(log_mask);
            game.Run();
        }
    } else {
        if (vis_choice == 1 && log_file_choice == 1) {
            Game<EndlessLevelStrategy, StandardRenderConfig, SingleFileLogPolicy> game(log_mask);
            game.Run();
        } else if (vis_choice == 1 && log_file_choice == 2) {
            Game<EndlessLevelStrategy, StandardRenderConfig, SplitFileLogPolicy> game(log_mask);
            game.Run();
        } else if (vis_choice == 2 && log_file_choice == 1) {
            Game<EndlessLevelStrategy, FileRenderConfig, SingleFileLogPolicy> game(log_mask);
            game.Run();
        } else {
            Game<EndlessLevelStrategy, FileRenderConfig, SplitFileLogPolicy> game(log_mask);
            game.Run();
        }
    }
}