#include "handlers/SaveHandler.hpp"

#include "asp/fs/fs.hpp"
#include "handlers/settings/Settings.hpp"
#include "handlers/DataMigrationHandler.hpp"
#include "handlers/DeathTrackerHandler.hpp"
#include "handlers/LogHandler.hpp"
#include "types/LevelInfo.hpp"
#include "ui/DCPDebugOverlay.hpp"
#include "utils/FileUtils.hpp"
#include "utils/LevelUtils.hpp"
#include "utils/Utils.hpp"

using namespace geode::prelude;

bool SaveHandler::shouldLoad{};
std::string SaveHandler::currentLevelID{};
std::string SaveHandler::currentLevelName{};
RunCounter SaveHandler::runs{};

const std::string& SaveHandler::getCurrentLevelID() {
  return currentLevelID;
}

SaveHandlerLevelInfo SaveHandler::getInternalInfo() {
  return {
    .currentLevelName = currentLevelName,
    .currentLevelID = currentLevelID,
    .shouldLoad = shouldLoad
  };
}

bool SaveHandler::isLevelSet(const std::string& current) {
  return !currentLevelID.empty() && (current.empty() || currentLevelID == current);
}

void SaveHandler::setLevel(GJGameLevel* level) {
  shouldLoad = !level->isPlatformer();
  currentLevelID = LevelUtils::getLevelID(level);
  currentLevelName = level->m_levelName;
  DCPDebugOverlay::updateContent();
}

void SaveHandler::unsetLevel() {
  shouldLoad = false;
  currentLevelID.clear();
  currentLevelName.clear();
  runs.clear();
  DCPDebugOverlay::updateContent();
}

void SaveHandler::ensureDirectoryCreated() {
  if (!pathExists(currentLevelID, SavePathType::DIR)) {
    (void)asp::fs::createDirAll(getLevelPath(currentLevelID, SavePathType::DIR));
  }
}

asp::fs::Path SaveHandler::getLevelPath(const std::string& levelID, const SavePathType type) {
  switch (type) {
    case SavePathType::DATA: return PATH / levelID / "data";
    case SavePathType::INFO: return PATH / levelID / "info";
    case SavePathType::BEST: return PATH / levelID / "best";
    case SavePathType::DIR:
    default: return PATH / levelID;
  }
}

bool SaveHandler::pathExists(const std::string& levelID, const SavePathType type) {
  return getLevelPath(levelID, type).exists();
}

/** @param runKey This key is the most precise variant */
void SaveHandler::incrementRun(const std::string& runKey) {
  if (!shouldLoad) return;

  auto key = runKey;
  int newRunDataCount = 0;

  // completion, already clamped to 100.00f -> reuse integer variant (if present)
  // only if most precise variant is missing
  if (key.starts_with("100")) {
    if (const auto& it = runs.find("100"); it != runs.end()) {
      newRunDataCount = it->second.count;
    }
  }

  while (!key.empty()) {
    if (!runs.contains(key)) {
      runs[key] = RunData{
        .count = newRunDataCount,
        .precision = LevelUtils::getKeyPrecision(key),
        .parent = LevelUtils::getParentKey(key),
      };
    }
    runs[key].count++;
    key = runs[key].parent;
  }
  LogHandler::info("Saved run: {}x{}", runKey, runs[runKey].count);
}

int SaveHandler::getRunCount(const std::string& runKey) {
  if (runs.contains(runKey)) return runs.at(runKey).count;
  return 0;
}

SaveRunStats SaveHandler::getRunStats(const std::string& levelID) {
  const auto counter = getSavedData(levelID);

  int totalRunCount = 0;
  int completions = 0;

  for (const auto& [runKey, runData] : counter) {
    if (runData.precision > 0) continue;
    if (runKey == "100") completions = runData.count;
    totalRunCount += runData.count;
  }

  return {
    .attempts = totalRunCount,
    .completions = completions
  };
}

OldDeathCounter SaveHandler::parseVanillaDeathCount(const std::string& deathStr) {
  // format: <percent_int>,<count> -> repeat & separated by comma
  const auto tokens = string::split(deathStr, ",");

  if (tokens.size() % 2 != 0) {
    LogHandler::warn("Invalid vanilla death counter data");
    return {};
  }

  OldDeathCounter res = {};
  for (int i = 0; i < tokens.size(); i += 2) {
    res[tokens.at(i)] += utils::numFromString<int>(tokens.at(i + 1)).unwrapOrDefault();
  }

  return res;
}

OldDeathCounter SaveHandler::parseVanillaRunCount(const std::string& runStr) {
  // format: <start_percent_int>,<end_percent_int>,<count> -> repeat & separated by comma
  const auto tokens = string::split(runStr, ",");

  if (tokens.size() % 3 != 0) {
    LogHandler::warn("Invalid vanilla run counter data");
    return {};
  }

  OldDeathCounter res = {};
  for (int i = 0; i < tokens.size(); i += 3) {
    if (tokens.at(i) == "0") {
      res[tokens.at(i + 1)] += utils::numFromString<int>(tokens.at(i + 2)).unwrapOrDefault();
    } else {
      const auto runKey = fmt::format("{}-{}", tokens.at(i), tokens.at(i + 1));
      res[runKey] += utils::numFromString<int>(tokens.at(i + 2)).unwrapOrDefault();
    }
  }

  return res;
}

void SaveHandler::mergeTrackerData(const std::string& levelID) {
  const std::string dataSource = Settings::getMergeDataSource();
  LogHandler::info("Merge tracker data: level={}, source={}", levelID, dataSource);

  RunCounter otherData;

  if (dataSource == MERGE_DATA_SOURCE_MOD) {
    otherData = getLatestLinkedData(levelID);
    if (otherData.empty()) {
      otherData = DataMigrationHandler::parseOldData(DeathTrackerHandler::getSaveData(levelID));
    }
  } else if (const auto res = LevelUtils::getLevel(levelID); res.level) {
    // vanilla, fallback or invalid
    auto totalVanillaCounter = parseVanillaDeathCount(res.level->m_deathsPerPercent);

    for (
      const auto vanillaRunCounter = parseVanillaRunCount(res.level->m_startPosDeathCounts);
      const auto& [key, count] : vanillaRunCounter
    ) {
      totalVanillaCounter[key] += count;
    }
    otherData = DataMigrationHandler::parseOldData(totalVanillaCounter);
  }

  // merge
  if (otherData.empty()) return;

  bool changed = false;
  for (const auto& [runKey, runData] : otherData) {
    if (!runs.contains(runKey) || runs[runKey].count < runData.count) {
      runs[runKey] = runData;
      changed = true;
    }
  }
  if (changed) saveData();
}

RunCounter SaveHandler::getSavedData(const std::string& levelID) {
  if (!pathExists(levelID, SavePathType::DATA)) {
    LogHandler::warn("Data save file not found: level={}", levelID);
    return {};
  }

  const auto [success, val] = FileUtils::tryRead(getLevelPath(levelID, SavePathType::DATA));
  if (!success) {
    LogHandler::warn("Read saved data failed: level={}", levelID);
    return {};
  }

  LogHandler::info("Load own mod data: level={}", levelID);
  return Utils::tryParse<RunCounter>(val).second;
}

RunCounter SaveHandler::getLatestLinkedData(const std::string& levelID) {
  const auto linkedLevels = DeathTrackerHandler::getLinkedLevels(levelID);

  std::vector<std::pair<std::string, asp::SystemTime>> linkedLevelFiles = {};
  for (const auto& linkedLevelID : linkedLevels) {
    if (!pathExists(linkedLevelID, SavePathType::DATA)) continue;
    const auto metadataRes = getLevelPath(linkedLevelID, SavePathType::DATA).metadata();
    if (metadataRes.isErr()) {
      LogHandler::error("Read metadata failed: level={}", linkedLevelID);
      continue;
    }
    linkedLevelFiles.emplace_back(
      linkedLevelID,
      metadataRes.unwrap().modifiedAt.value_or(asp::SystemTime{})
    );
  }

  LogHandler::info("Linked level files count: {}", linkedLevelFiles.size());
  if (linkedLevelFiles.empty()) return {};

  std::ranges::sort(
    linkedLevelFiles,
    [](auto const& a, auto const& b) { return a.second > b.second; }
  );

  LogHandler::info("Last modified linked level: {}", linkedLevelFiles[0].first);
  return getSavedData(linkedLevelFiles[0].first);
}

LevelInfo SaveHandler::getLevelInfo() {
  if (!isLevelSet()) return {};
  return LevelInfo{
    .id = currentLevelID,
    .name = currentLevelName,
  };
}

void SaveHandler::saveCurrentLevelInfo() {
  if (!isLevelSet()) return;
  const auto success = FileUtils::tryWrite(
    getLevelPath(currentLevelID, SavePathType::INFO), matjson::Value(getLevelInfo())
  );
  LogHandler::info("Save general info {}: level={}", success ? "succeeded" : "failed", currentLevelID);
}

void SaveHandler::loadSaveData() {
  if (!isLevelSet()) return;
  if (!shouldLoad) {
    LogHandler::info("Marked to not load, possibly platformer: level={}", currentLevelID);
    unsetLevel();
    return;
  }
  LogHandler::info("Loading runs: name={}, id={}", currentLevelName, currentLevelID);

  ensureDirectoryCreated();
  saveCurrentLevelInfo();

  runs = getSavedData(currentLevelID);
  mergeTrackerData(currentLevelID);
}

void SaveHandler::saveData() {
  if (!isLevelSet()) return;
  if (!shouldLoad) {
    LogHandler::info("Marked to not save, possibly platformer: level={}", currentLevelID);
    return;
  }

  saveCurrentLevelInfo();
  const auto success = FileUtils::tryWrite(
    getLevelPath(currentLevelID, SavePathType::DATA),
    matjson::Value(runs)
  );
  LogHandler::info("Save data {}: name={}, id={}", success ? "succeeded" : "failed", currentLevelName, currentLevelID);
}

bool SaveHandler::deleteSavedData(const std::string& levelID) {
  if (levelID.empty() || !pathExists(levelID, SavePathType::DIR)) return false;
  const auto path = getLevelPath(levelID, SavePathType::DIR);
  const auto success = FileUtils::tryRemoveDirectory(path);
  LogHandler::info("Delete data {}: level={}", success ? "succeeded" : "failed", levelID);
  return success;
}

void SaveHandler::saveCurrentBest(const float percent) {
  if (!isLevelSet()) return;
  const auto success = FileUtils::tryWriteString(
    getLevelPath(currentLevelID, SavePathType::BEST),
    LevelUtils::formatPercent(percent)
  );
  LogHandler::info("Save best: best={}, level={}, success={}", percent, currentLevelID, success);
}

float SaveHandler::getSavedCurrentBest(const std::string& levelID) {
  if (levelID.empty()) return 0.f;

  const auto [success, percentStr] = FileUtils::tryReadString(
    getLevelPath(levelID, SavePathType::BEST)
  );
  if (!success) return 0.f;
  const auto parseRes = utils::numFromString<float>(percentStr);
  if (parseRes.isErr()) return 0.f;
  return parseRes.unwrap();
}

LevelInfoFromFileResult SaveHandler::getLevelInfoFromFile(const std::string& levelID, const bool shouldLog) {
  if (!pathExists(levelID, SavePathType::INFO)) return LevelInfoFromFileResult{"", ""};

  const auto [levelInfoSuccess, levelInfoValue] = FileUtils::tryRead(
    getLevelPath(levelID, SavePathType::INFO),
    shouldLog
  );
  if (!levelInfoSuccess) return LevelInfoFromFileResult{"", ""};
  const auto [id, name] = Utils::tryParse<LevelInfo>(levelInfoValue).second;

  return LevelInfoFromFileResult{
    .id = id,
    .name = name,
  };
}

LevelSaveDataMetadata SaveHandler::getMetadata(const std::string& levelID) {
  if (!pathExists(levelID, SavePathType::DIR) || !pathExists(levelID, SavePathType::DATA)) return {0, {}};
  const auto size = FileUtils::getDirectorySize(getLevelPath(levelID, SavePathType::DIR));
  const auto lastModifiedTime = FileUtils::getFileLastWriteTime(getLevelPath(levelID, SavePathType::DATA));
  return {size, lastModifiedTime};
}
