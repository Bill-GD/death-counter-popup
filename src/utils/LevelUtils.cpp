#include "utils/LevelUtils.hpp"

#include "cvolton.level-id-api/EditorIDs.hpp"
#include "handlers/LogHandler.hpp"
#include "handlers/SaveHandler.hpp"
#include "utils/Constants.hpp"
#include "utils/Utils.hpp"

std::string LevelUtils::levelTypeToString(const GJLevelType type) {
  switch (type) {
    case GJLevelType::Main: return "Main";
    case GJLevelType::Editor: return "Editor";
    case GJLevelType::Saved: return "Saved";
    case GJLevelType::SearchResult: return "SearchResult";
    case GJLevelType::Default:
    default: return "Default";
  }
}

GJLevelType LevelUtils::stringToLevelType(const std::string& typeString) {
  if (typeString == "Main") return GJLevelType::Main;
  if (typeString == "Editor") return GJLevelType::Editor;
  if (typeString == "Saved") return GJLevelType::Saved;
  if (typeString == "SearchResult") return GJLevelType::SearchResult;
  return GJLevelType::Default;
}

std::string LevelUtils::formatPercent(const float& percent, const float& maxClamp) {
  const auto clampedPercent = std::clamp(percent, 0.f, maxClamp);
  const auto num = std::pow(10.0, Constants::MAX_PRECISION);
  const auto truncated = std::trunc(clampedPercent * num) / num;
  return fmt::format("{:.{}f}", truncated, Constants::MAX_PRECISION);
}

std::string LevelUtils::addPercentageSymbol(const std::string& runKey) {
  auto [start, end] = Utils::splitOnce(runKey, '-');
  if (end.empty()) {
    return start + "%";
  }
  return start + "%-" + end + "%";
}

/**
 * @return Pair: 1st - formatted run key, 2nd - parent key
 */
std::pair<std::string, std::string> LevelUtils::computeRunKeys(const std::string& key) {
  if (key.empty()) return {"", ""};
  // filters negative progress (still dont know how they exist)
  if (key.contains('-') && !key.starts_with('-')) {
    const auto [start, end] = Utils::splitOnce(key, '-');
    const auto [startLeft, startRight] = Utils::splitOnce(start, '.');
    const auto [endLeft, endRight] = Utils::splitOnce(end, '.');

    const int precision = std::max(startRight.size(), endRight.size());
    const auto paddedStartRight = Utils::padToPrecision(startRight, precision);
    const auto paddedEndRight = Utils::padToPrecision(endRight, precision);

    std::string newKey = startLeft;
    if (precision > 0) {
      newKey += "." + paddedStartRight;
    }
    newKey += "-" + endLeft;
    if (precision > 0) {
      newKey += "." + paddedEndRight;
    }

    if (precision > 0) {
      std::string parentStart = startLeft;
      if (paddedStartRight.size() > 1) {
        parentStart += "." + paddedStartRight.substr(0, paddedStartRight.size() - 1);
      }
      std::string parentEnd = endLeft;
      if (paddedEndRight.size() > 1) {
        parentEnd += "." + paddedEndRight.substr(0, paddedEndRight.size() - 1);
      }
      return {newKey, parentStart + "-" + parentEnd};
    }
    return {newKey, ""};
  }

  if (key.contains('.')) {
    const auto [left, right] = Utils::splitOnce(key, '.');
    std::string parent = left;
    if (right.size() > 1) {
      parent += "." + right.substr(0, right.size() - 1);
    }
    return {key, parent};
  }

  return {key, ""};
}

std::string LevelUtils::getParentKey(const std::string& key) {
  if (key.empty()) return "";
  if (key.contains('-') && !key.starts_with('-')) {
    const auto [start, end] = Utils::splitOnce(key, '-');
    const auto [startLeft, startRight] = Utils::splitOnce(start, '.');
    const auto [endLeft, endRight] = Utils::splitOnce(end, '.');

    const int precision = std::max(startRight.size(), endRight.size());
    const auto paddedStartRight = Utils::padToPrecision(startRight, precision);
    const auto paddedEndRight = Utils::padToPrecision(endRight, precision);

    if (precision > 0) {
      std::string parentStart = startLeft;
      if (paddedStartRight.size() > 1) {
        parentStart += "." + paddedStartRight.substr(0, paddedStartRight.size() - 1);
      }
      std::string parentEnd = endLeft;
      if (paddedEndRight.size() > 1) {
        parentEnd += "." + paddedEndRight.substr(0, paddedEndRight.size() - 1);
      }
      return parentStart + "-" + parentEnd;
    }
    return "";
  }

  if (key.contains('.')) {
    const auto [left, right] = Utils::splitOnce(key, '.');
    std::string parent = left;
    if (right.size() > 1) {
      parent += "." + right.substr(0, right.size() - 1);
    }
    return parent;
  }

  return "";
}

std::vector<std::string> LevelUtils::getAllParentKeys(const std::string& key) {
  if (key.empty()) return {};

  if (key.contains('-') && !key.starts_with('-')) {
    const auto [start, end] = Utils::splitOnce(key, '-');
    const auto [startLeft, startRight] = Utils::splitOnce(start, '.');
    const auto [endLeft, endRight] = Utils::splitOnce(end, '.');

    const int precision = std::max(startRight.size(), endRight.size());
    const auto paddedStartRight = Utils::padToPrecision(startRight, precision);
    const auto paddedEndRight = Utils::padToPrecision(endRight, precision);

    std::vector list = {startLeft + "-" + endLeft};

    int i = 1;
    while (i < precision) {
      std::string parentKey = startLeft;
      parentKey += "." + paddedStartRight.substr(0, paddedStartRight.size() - precision + i);
      parentKey += "-" + endLeft;
      parentKey += "." + paddedEndRight.substr(0, paddedEndRight.size() - precision + i);
      list.push_back(parentKey);
      i++;
    }

    return list;
  }

  if (key.contains('.')) {
    const auto [left, right] = Utils::splitOnce(key, '.');
    std::vector list = {left};
    const int precision = right.size();

    int i = 1;
    while (i < precision) {
      list.push_back(left + "." + right.substr(0, right.size() - precision + i));
      i++;
    }
    return list;
  }

  return {};
}

std::string LevelUtils::getKeyByPrecision(const std::string& key, const int& precision) {
  auto allKeys = getAllParentKeys(key);
  allKeys.push_back(key);
  const int maxAvailable = static_cast<int>(allKeys.size()) - 1;
  const int maxPrecision = std::min(Constants::MAX_PRECISION, maxAvailable);
  const int clampedPrecision = std::clamp(precision, 0, maxPrecision);
  return allKeys.at(clampedPrecision);
}

int LevelUtils::getKeyPrecision(const std::string& key) {
  std::string part = key;

  if (key.contains('-') && !key.starts_with('-')) {
    part = Utils::splitOnce(key, '-').first;
  }
  if (!part.contains('.')) { return 0; }

  const auto [_, right] = Utils::splitOnce(part, '.');
  return right.size();
}

bool LevelUtils::isLevelCompleted(GJGameLevel* level) {
  return level->m_newNormalPercent2.value() == 100;
}

bool LevelUtils::isGauntletLevel(const GJGameLevel* level) {
  return level->m_gauntletLevel;
}

bool LevelUtils::isDailyLevel(GJGameLevel* level) {
  return level->m_dailyID > 0;
}

float LevelUtils::getCurrentBest(GJGameLevel* level) {
  if (!level) return 0.f;

  const auto levelBest = static_cast<float>(std::max(level->m_normalPercent.value(), level->m_newNormalPercent2.value()));
  const float savedBest = SaveHandler::getSavedCurrentBest(getLevelID(level));
  return savedBest <= 0.f || savedBest >= levelBest + 1 || levelBest > savedBest
           ? levelBest
           : savedBest;
}

std::string LevelUtils::getLevelID(GJGameLevel* level) {
  auto levelID = std::to_string(level->m_levelID.value());

  switch (level->m_levelType) {
    case GJLevelType::Editor: {
      // auto original = level->m_originalLevel;
      const auto editorID = EditorIDs::getID(level);
      // return original.value() > 0
      //          ? std::to_string(original.value())
      //          : std::to_string(editorID) + "-editor";
      return std::to_string(editorID) + "-editor";
    }
    case GJLevelType::Main: {
      levelID += "-local";
      break;
    }
    case GJLevelType::Default:
    case GJLevelType::SearchResult:
    case GJLevelType::Saved: {
      if (isDailyLevel(level)) levelID += "-daily";
      else if (isGauntletLevel(level)) levelID += "-gauntlet";
      break;
    }
  }
  return levelID;
}

LevelIDParseResult LevelUtils::parseLevelID(const std::string& levelID) {
  int id = 0;
  auto levelType = GJLevelType::Default;
  bool isDaily = false;
  bool isGauntlet = false;

  if (!levelID.empty() && std::isdigit(levelID.at(0))) {
    if (levelID.contains('-')) {
      const auto [idStr, type] = Utils::splitOnce(levelID, '-');
      const auto parseRes = utils::numFromString<int>(idStr);
      id = parseRes.unwrapOrDefault();

      if (type == "local") levelType = GJLevelType::Main;
      else if (type == "editor") levelType = GJLevelType::Editor;
      else if (type == "daily" || type == "gauntlet") {
        isDaily = type == "daily";
        isGauntlet = type == "gauntlet";
        levelType = GJLevelType::Saved;
      }
    } else {
      const auto parseRes = utils::numFromString<int>(levelID);
      id = parseRes.unwrapOrDefault();
      levelType = GJLevelType::Saved;
    }
  }
  return LevelIDParseResult{
    id,
    levelType,
    isDaily,
    isGauntlet,
  };
}

FetchSavedLevelResult LevelUtils::getLevel(const std::string& id) {
  const auto [idNum, levelType, isDaily, isGauntlet] = parseLevelID(id);

  const auto gameManager = GameLevelManager::sharedState();
  GJGameLevel* level;
  switch (levelType) {
    case GJLevelType::Main: {
      level = LevelTools::getLevel(idNum, true);
      break;
    }
    case GJLevelType::Editor: {
      level = EditorIDs::getLevelByID(idNum);
      break;
    }
    case GJLevelType::SearchResult:
    case GJLevelType::Saved: {
      if (isDaily) level = gameManager->getSavedDailyLevelFromLevelID(idNum);
      else if (isGauntlet) level = gameManager->getSavedGauntletLevel(idNum);
      else level = gameManager->getSavedLevel(idNum);
      break;
    }
    case GJLevelType::Default:
    default: {
      level = nullptr;
      break;
    }
  }
  return {.id = idNum, .type = levelType, .level = level};
}

bool LevelUtils::isModLoaded(const std::string& modID) {
  return Loader::get()->isModLoaded(modID);
}

// EndTriggerGameObject* LevelUtils::getLastEndTrigger(const PlayLayer* layer) {
//   std::vector<EndTriggerGameObject*> endTriggers = {};
//   for (const auto& child : layer->m_objects->asExt<GameObject*>()) {
//     if (auto endTrigger = typeinfo_cast<EndTriggerGameObject*>(child)) {
//       endTriggers.push_back(endTrigger);
//     }
//   }
//   return endTriggers.empty() ? nullptr : endTriggers.back();
// }
//
// EndPortalObject* LevelUtils::getEndWall(const PlayLayer* layer) {
//   for (const auto& child : layer->m_objects->asExt<GameObject*>()) {
//     if (auto endPortal = typeinfo_cast<EndPortalObject*>(child)) {
//       return endPortal;
//     }
//   }
//   LogHandler::warn("No endwall found in level, this should not happen");
//   return nullptr;
// }

void LevelUtils::dumpLevelInfo(GJGameLevel* level) {
  LogHandler::info("===== GJGameLevel =====");

  LogHandler::info("ID               : {}", level->m_levelID);
  LogHandler::info("Name             : {}", level->m_levelName);
  LogHandler::info("Original         : {}", level->m_originalLevel);
  LogHandler::info("Creator          : {}", level->m_creatorName);
  LogHandler::info("Creator ID       : {}", level->m_userID);

  LogHandler::info("Attempts         : {}", level->m_attempts);
  LogHandler::info("Jumps            : {}", level->m_jumps);
  LogHandler::info("Clicks           : {}", level->m_clicks);
  LogHandler::info("Normal %         : {}", level->m_normalPercent);
  LogHandler::info("Practice %       : {}", level->m_practicePercent);
  LogHandler::info("New Normal %     : {}", level->m_newNormalPercent2);
  LogHandler::info("Working Time 1   : {}", level->m_workingTime);
  LogHandler::info("Working Time 2   : {}", level->m_workingTime2);
  LogHandler::info("Attempt Time     : {}", level->m_attemptTime);
  // LogHandler::info("Timestamp        : {}", level->m_timestamp);

  LogHandler::info("Stars            : {}", level->m_stars);
  LogHandler::info("Orbs             : {}", level->m_orbCompletion);
  LogHandler::info("Coins            : {}", level->m_coins);

  LogHandler::info("Difficulty       : {}", static_cast<int>(level->m_difficulty));
  LogHandler::info("Level Type       : {}", levelTypeToString(level->m_levelType));
  LogHandler::info("Length           : {}", level->m_levelLength);
}

// void LevelUtils::dumpAttemptInfo() {
//   const auto playLayer = PlayLayer::get();
//   const auto game = GJBaseGameLayer::get();
//   const auto level = playLayer->m_level;
//   const auto levelID = getLevelID(level);
//   const auto name = level->m_levelName;
//   const auto startPos = game->m_startPosObject;
//   const auto endTrigger = getLastEndTrigger(playLayer);
//   const auto endWall = getEndWall(playLayer);
//
//   LogHandler::info("");
//   LogHandler::info("======= AttemptInfo =======");
//   LogHandler::info("level id                       : {}", levelID);
//   LogHandler::info("level name                     : {}", level->m_levelName);
//   LogHandler::info("player pos                     : {}", game->m_player1->getPositionX());
//   LogHandler::info("startpos                       : {}", startPos != nullptr ? startPos->getPositionX() : 0);
//   LogHandler::info("endTrigger                     : {}", endTrigger != nullptr ? endTrigger->getPositionX() : 0);
//   LogHandler::info("endWall                        : {}", endWall != nullptr ? endWall->getPositionX() : 0);
//   LogHandler::info("level time                     : {}", game->m_gameState.m_levelTime);
//   LogHandler::info("total time                     : {}", game->m_gameState.m_totalTime);
//   LogHandler::info("timestamp                      : {}", game->m_level->m_timestamp);
//   LogHandler::info("level length                   : {}", game->m_levelLength);
//   LogHandler::info(
//     "currentPercent                 : {} ({})",
//     playLayer->getCurrentPercent(),
//     formatPercent(playLayer->getCurrentPercent())
//   );
//
//   if (game->m_level->m_timestamp > 0) {
//     LogHandler::info(
//       "eclipse percent (timestamp > 0): {}",
//       static_cast<float>(game->m_gameState.m_levelTime * 240.f) / game->m_level->m_timestamp * 100.f
//     );
//   } else {
//     LogHandler::info(
//       "eclipse percent                : {}",
//       game->m_player1->getPositionX() / game->m_levelLength * 100.f
//     );
//   }
//   LogHandler::info("======= AttemptInfo =======");
//   LogHandler::info("");
// }
