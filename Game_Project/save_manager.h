#pragma once
#include <string>
#include <memory>
#include <istream>
#include "game_engine.h"
#include "i_logger.h"

class SaveManager {
public:
    bool SaveToFile(const std::string& filename,
                    const GameEngine& engine,
                    int current_level_index,
                    ILogger* logger) const;

    bool LoadFromFile(const std::string& filename,
                      GameEngine& engine,
                      int& out_level_index,
                      ILogger* logger) const;

private:
    std::unique_ptr<IStatus> ParseStatus(std::istream& in) const;
    std::unique_ptr<IAbility> ParseAbility(std::istream& in) const;
    std::unique_ptr<IItem> ParseItem(std::istream& in) const;
    bool ReadRobotBlock(std::istream& in, Robot& robot, int& out_x, int& out_y, bool allow_zero_hp) const;
};