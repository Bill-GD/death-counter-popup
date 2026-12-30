#include "handlers/DeathTrackerHandler.hpp"

#include "asp/fs/fs.hpp"
#include "handlers/LogHandler.hpp"
#include "utils/FileUtils.hpp"
#include "utils/LevelUtils.hpp"
#include "utils/Utils.hpp"

using namespace geode::prelude;

std::string DeathTrackerHandler::formatUnits(const int units) {
  const auto percent = static_cast<double>(units) / std::pow(10.0, DT_PRECISION);
  return LevelUtils::formatPercent(static_cast<float>(percent));
}

OldDeathCounter DeathTrackerHandler::parseNewDTFormat(const DTNewRunEntries& runEntries) {
  OldDeathCounter result{};
  for (const auto& [startUnits, endUnits, deaths] : runEntries) {
    const auto endPercent = formatUnits(endUnits);
    const auto runKey = startUnits <= 0
                          ? endPercent
                          : formatUnits(startUnits) + "-" + endPercent;
    result[runKey] += deaths;
  }
  return result;
}

bool DeathTrackerHandler::isSaveExists(const std::string& levelID) {
  const auto dirPath = PATH / levelID;
  return dirPath.exists() && (dirPath / METADATA_FILENAME).exists();
}

std::set<std::string> DeathTrackerHandler::getLinkedLevels(const std::string& levelID) {
  if (!LevelUtils::isModLoaded("elohmrow.death_tracker") || !isSaveExists(levelID)) return {};

  const auto filePath = PATH / levelID / METADATA_FILENAME;
  auto [success, val] = FileUtils::tryRead(filePath);

  if (!success) {
    LogHandler::info("Read DT metadata failed: path={}", levelID + "/" + METADATA_FILENAME);
    return {};
  }
  // checking for keye explicitly
  // although the value would be null matjson::Value if key doesn't exist, thus can't be parsed -> tryParse returns empty value
  if (!val.contains("LinkedLevels")) return {};
  return Utils::tryParse<std::set<std::string>>(val["LinkedLevels"]).second;
}

OldDeathCounter DeathTrackerHandler::getDeaths(const std::string& levelID) {
  const auto filePath = PATH / levelID / GENERAL_FILENAME;
  auto [readSuccess , val] = FileUtils::tryRead(filePath);

  if (!readSuccess) {
    LogHandler::info("Read DT deaths failed: path={}", levelID + "/" + GENERAL_FILENAME);
    return {};
  }

  OldDeathCounter allRuns = {};

  if (val.contains("deaths")) {
    if (
      const auto [deathParseSuccess, dtDeaths] = Utils::tryParse<OldDeathCounter>(val["deaths"]);
      deathParseSuccess
    ) {
      allRuns.insert(dtDeaths.begin(), dtDeaths.end());
      LogHandler::info("Read & parsed old DT deaths: level={}", levelID);
    } else if (val["deaths"].contains("entries")) {
      if (
        const auto [success, parsed] = Utils::tryParse<DTNewRunEntries>(val["deaths"]["entries"]);
        success
      ) {
        const auto parsedRun = parseNewDTFormat(parsed);
        allRuns.insert(parsedRun.begin(), parsedRun.end());
        LogHandler::info("Read & parsed new DT deaths: level={}", levelID);
      }
    }
  }

  if (val.contains("runs")) {
    if (
      const auto [runParseSuccess, dtRuns] = Utils::tryParse<OldDeathCounter>(val["runs"]);
      runParseSuccess
    ) {
      allRuns.insert(dtRuns.begin(), dtRuns.end());
      LogHandler::info("Read & parsed old DT deaths: level={}", levelID);
    } else if (val["runs"].contains("entries")) {
      if (
        const auto [success, parsed] = Utils::tryParse<DTNewRunEntries>(val["runs"]["entries"]);
        success
      ) {
        const auto parsedRun = parseNewDTFormat(parsed);
        allRuns.insert(parsedRun.begin(), parsedRun.end());
        LogHandler::info("Read & parsed new DT runs: level={}", levelID);
      }
    }
  }

  return allRuns;
}

OldDeathCounter DeathTrackerHandler::mergeDeaths(const std::set<std::string>& levelIDs) {
  OldDeathCounter result = {};
  for (const auto& levelID : levelIDs) {
    for (
      const auto levelDeaths = getDeaths(levelID);
      const auto& [key, value] : levelDeaths
    ) {
      result[key] += value;
    }
  }
  return result;
}

OldDeathCounter DeathTrackerHandler::getSaveData(const std::string& levelID) {
  auto linkedLevels = getLinkedLevels(levelID);
  linkedLevels.insert(levelID);
  return mergeDeaths(linkedLevels);
}
