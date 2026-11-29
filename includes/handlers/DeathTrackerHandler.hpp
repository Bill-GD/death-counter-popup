#pragma once

#include <Geode/Geode.hpp>
#include <types/types.hpp>

using namespace geode::prelude;

class DeathTrackerHandler {
  const static inline auto PATH = Mod::get()->getSaveDir().parent().value() / "elohmrow.death_tracker" / "levels";
  static constexpr auto METADATA_FILENAME = "metadata";
  static constexpr auto GENERAL_FILENAME = "general.dt";

public:
  static bool isSaveExists(const std::string& levelID);
  static std::set<std::string> getLinkedLevels(const std::string& levelID);
  static OldDeathCounter getDeaths(const std::string& levelID);
  static OldDeathCounter mergeDeaths(const std::set<std::string>& levelIDs);
  static OldDeathCounter getSaveData(const std::string& levelID);
};
