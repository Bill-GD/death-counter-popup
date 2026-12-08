#pragma once

#include "Geode/Geode.hpp"
#include "types/LevelInfo.hpp"
#include "types/types.hpp"

using namespace geode::prelude;

enum class SavePathType { DIR, DATA, INFO, BEST };

inline constexpr std::string_view MERGE_DATA_SOURCE_MOD = "mod";
inline constexpr std::string_view MERGE_DATA_SOURCE_VANILLA = "vanilla";

class SaveHandler {
  static bool shouldLoad;
  static std::string currentLevelName;
  static std::string currentLevelID;

  static asp::fs::Path getLevelPath(const std::string& levelID, SavePathType type);
  static bool pathExists(const std::string& levelID, SavePathType type);

  static RunCounter getLatestLinkedData();

  static LevelInfo getLevelInfo();
  static void saveCurrentLevelInfo();

public:
  const static inline auto PATH = Mod::get()->getSaveDir() / "levels";
  static RunCounter runs;

  static const std::string& getCurrentLevelID();

  static bool isLevelSet();
  static void setLevel(GJGameLevel* level);
  static void unsetLevel();
  static void ensureDirectoryCreated();
  static void incrementRun(const std::string& runKey);
  static RunCounter getSavedData(const std::string& levelID);
  static void loadSaveData();
  static void saveData();
  static bool deleteSavedData(const std::string& levelID);

  static void saveCurrentBest(float percent);
  static float getSavedCurrentBest();
  static LevelInfoFromFileResult getLevelInfoFromFile(const std::string& levelID, bool shouldLog = true);
  static LevelSaveDataMetadata getMetadata(const std::string& levelID);
};
