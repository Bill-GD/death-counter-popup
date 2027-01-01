#pragma once

#include "Geode/Geode.hpp"
#include "types/types.hpp"

using namespace geode::prelude;

class DeathTrackerHandler {
  const static inline auto PATH = Mod::get()->getSaveDir().parent().value() / "elohmrow.death_tracker" / "levels";
  static constexpr auto METADATA_FILENAME = "metadata";
  static constexpr auto GENERAL_FILENAME = "general.dt";
  static constexpr int DT_PRECISION = 6;

  static std::string formatUnits(int units);
  static OldDeathCounter parseNewDTFormat(const DTNewRunEntries& runEntries);
  static void mergeRuns(OldDeathCounter& target, const OldDeathCounter& source);
  static void parseSection(
    const matjson::Value& data,
    const std::string& propName,
    const std::string& levelID,
    OldDeathCounter& target
  );

public:
  static bool isSaveExists(const std::string& levelID);
  static std::set<std::string> getLinkedLevels(const std::string& levelID);
  static OldDeathCounter getDeaths(const std::string& levelID);
  static OldDeathCounter mergeDeaths(const std::set<std::string>& levelIDs);
  static OldDeathCounter getSaveData(const std::string& levelID);
};
