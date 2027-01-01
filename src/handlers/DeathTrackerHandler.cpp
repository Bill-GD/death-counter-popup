#include "handlers/DeathTrackerHandler.hpp"

#include "asp/fs/fs.hpp"
#include "handlers/LogHandler.hpp"
#include "utils/Constants.hpp"
#include "utils/FileUtils.hpp"
#include "utils/LevelUtils.hpp"
#include "utils/Utils.hpp"

using namespace geode::prelude;

std::string DeathTrackerHandler::formatUnits(const int units) {
  static const auto dtFactor = static_cast<int>(std::pow(10, DT_PRECISION));
  static const auto dcpFactor = static_cast<int>(std::pow(10, Constants::MAX_PRECISION));
  static const auto dropFactor = dtFactor / dcpFactor; // NOTE: divide by 0 if dt precision is smaller, update if so
  const auto truncated = std::clamp<int>(units, 0, 100 * dtFactor) / dropFactor;
  if constexpr (Constants::MAX_PRECISION == 0) return std::to_string(truncated);
  return fmt::format("{}.{:0{}d}", truncated / dcpFactor, truncated % dcpFactor, Constants::MAX_PRECISION);
}

OldDeathCounter DeathTrackerHandler::parseNewDTFormat(const DTNewRunEntries& runEntries) {
  OldDeathCounter result{};
  for (const auto& [startUnits, endUnits, deaths] : runEntries) {
    if (endUnits < 0 || deaths <= 0) continue;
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

void DeathTrackerHandler::mergeRuns(OldDeathCounter& target, const OldDeathCounter& source) {
  for (const auto& [key, count] : source) {
    target[key] += count;
  }
}

void DeathTrackerHandler::parseSection(
  const matjson::Value& data,
  const std::string& propName,
  const std::string& levelID,
  OldDeathCounter& target
) {
  if (!data.contains(propName)) return;

  const auto& prop = data[propName];
  if (prop.isObject() && prop.contains("entries") && prop["entries"].isArray()) {
    if (
      const auto [success, parsed] = Utils::tryParse<DTNewRunEntries>(prop["entries"]);
      success
    ) {
      mergeRuns(target, parseNewDTFormat(parsed));
      LogHandler::info("Read & parsed new DT {}: level={}", propName, levelID);
    }
    return;
  }
  if (
    const auto [success, parsed] = Utils::tryParse<OldDeathCounter>(prop);
    success
  ) {
    mergeRuns(target, parsed);
    LogHandler::info("Read & parsed old DT {}: level={}", propName, levelID);
  }
}

OldDeathCounter DeathTrackerHandler::getDeaths(const std::string& levelID) {
  const auto filePath = PATH / levelID / GENERAL_FILENAME;
  auto [readSuccess, data] = FileUtils::tryRead(filePath);

  if (!readSuccess) {
    LogHandler::info("Read DT deaths failed: path={}", levelID + "/" + GENERAL_FILENAME);
    return {};
  }

  OldDeathCounter allRuns = {};
  parseSection(data, "deaths", levelID, allRuns);
  parseSection(data, "runs", levelID, allRuns);
  return allRuns;
}

OldDeathCounter DeathTrackerHandler::mergeDeaths(const std::set<std::string>& levelIDs) {
  OldDeathCounter result = {};
  for (const auto& levelID : levelIDs) {
    mergeRuns(result, getDeaths(levelID));
  }
  return result;
}

OldDeathCounter DeathTrackerHandler::getSaveData(const std::string& levelID) {
  auto linkedLevels = getLinkedLevels(levelID);
  linkedLevels.insert(levelID);
  return mergeDeaths(linkedLevels);
}
