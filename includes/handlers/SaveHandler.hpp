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
  static RunCounter runs;

  static asp::fs::Path getLevelPath(const std::string& levelID, SavePathType type);
  static bool pathExists(const std::string& levelID, SavePathType type);

  static RunCounter getLatestLinkedData(const std::string& levelID);

  static LevelInfo getLevelInfo();
  static void saveCurrentLevelInfo();
  static void ensureDirectoryCreated();

  static OldDeathCounter parseVanillaDeathCount(const std::string& deathStr);
  static OldDeathCounter parseVanillaRunCount(const std::string& runStr);

public:
  const static inline auto BASE_PATH = Mod::get()->getSaveDir();
  const static inline auto PATH = BASE_PATH / "levels";

  static const std::string& getCurrentLevelID();
  static SaveHandlerLevelInfo getInternalInfo();

  static bool isLevelSet(const std::string& current = "");
  static void setLevel(GJGameLevel* level);
  static void unsetLevel();

  static void incrementRun(const std::string& runKey);
  static int getRunCount(const std::string& runKey);

  static SaveRunStats getRunStats(const std::string& levelID);

  static void mergeTrackerData(const std::string& levelID);
  static RunCounter getSavedData(const std::string& levelID);
  static void loadSaveData();
  static void saveData();
  static bool deleteSavedData(const std::string& levelID);

  static void saveCurrentBest(float percent);
  static float getSavedCurrentBest(const std::string& levelID);

  static LevelInfoFromFileResult getLevelInfoFromFile(const std::string& levelID, bool shouldLog = false);
  static LevelSaveDataMetadata getMetadata(const std::string& levelID);
};
