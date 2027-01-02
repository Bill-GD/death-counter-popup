#pragma once

#include "Geode/Geode.hpp"
#include "types/types.hpp"

using namespace geode::prelude;

class LevelUtils {
public:
  static std::string levelTypeToString(GJLevelType type);
  static GJLevelType stringToLevelType(const std::string& typeString);
  static std::string formatPercent(const float& percent, const float& maxClamp = 100.f);
  static std::string addPercentageSymbol(const std::string& runKey);
  static std::pair<std::string, std::string> computeRunKeys(const std::string& key);
  static std::string getParentKey(const std::string& key);
  static std::vector<std::string> getAllParentKeys(const std::string& key);
  /**
   * @param key The max precision key, provided by [formatPercent]
   * @param precision The target precision, clamped to [0, MAX_PRECISION]
   */
  static std::string getKeyByPrecision(const std::string& key, const int& precision);
  static int getKeyPrecision(const std::string& key);

  static bool isLevelCompleted(GJGameLevel* level);
  static bool isGauntletLevel(const GJGameLevel* level);
  static bool isDailyLevel(GJGameLevel* level);
  static float getCurrentBest(GJGameLevel* level);

  static std::string getLevelID(GJGameLevel* level);
  static LevelIDParseResult parseLevelID(const std::string& levelID);
  static FetchSavedLevelResult getLevel(const std::string& id);
  static bool isModLoaded(const std::string& modID);
  // static EndTriggerGameObject* getLastEndTrigger(const PlayLayer* layer);
  // static EndPortalObject* getEndWall(const PlayLayer* layer);

  static void dumpLevelInfo(GJGameLevel* level);
  // static void dumpAttemptInfo();
};
