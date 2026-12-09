#pragma once
#include <string>

namespace game_constants {

constexpr int kMinMapDimension = 10;
constexpr int kMaxMapDimension = 100;
constexpr int kDefaultMapHeight = 16;
constexpr int kDefaultMapWidth = 48;

constexpr int kDefaultMoveCost = 1;
constexpr int kDefaultSwampCost = 2;
constexpr int kSwampSpawnModulo = 9;
constexpr int kWallSpawnModulo = 11;

constexpr int kDefaultMaximumHp = 100;
constexpr int kDefaultMaximumEnergy = 100;
constexpr int kDefaultNewLevelXp = 100;
constexpr int kDefaultAttackDmg = 20;
constexpr int kDefaultPlayerAttackDmg = 45;
constexpr int kDefaultLvl = 1;
constexpr int kDefaultSpeed = 2;
constexpr int kDefaultPlayerSpeed = 3;
constexpr int kDefaultVisionRange = 6;

constexpr int kDefaultEnergyToRestore = 15;
constexpr int kDefaultHpValueForNewLvl = 20;
constexpr int kDefaultEnergyValueForNewLvl = 15;
constexpr int kDefaultValueXpForNewLvl = 50;
constexpr int kDefaultValueDmgForNewLvl = 10;
constexpr int kDefaultValueToHealAlly = 15;
constexpr int kDefaultValueToHealPlayer = 2;
constexpr int kXpForKilling = 60;

constexpr int kDefaultEnemiesNumber = 4;
constexpr int kDefaultSpawnInterval = 6;
constexpr int kWallGapForEnemy = 2;
constexpr int kWallGapForFactory = 3;

constexpr int kNoGridMovement = 0;
constexpr int kGridStep = 1;

constexpr int kDefaultSlowDuration = 2;
constexpr int kDefaultBurnDuration = 3;
constexpr int kDefaultBurnDamage = 10;
constexpr int kDefaultShieldAmount = 30;

constexpr const char* kControlsConfigFile = "controls.cfg";
constexpr const char* kVisualConfigFile = "visual.cfg";
constexpr const char* kFixedLevelsFile = "levels.cfg";
constexpr const char* kDefaultSaveFile = "savegame.dat";
constexpr const char* kSingleLogFile = "game.log";
constexpr const char* kInfoLogFile = "game_info.log";
constexpr const char* kErrorLogFile = "game_errors.log";

}