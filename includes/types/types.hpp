#pragma once

#include "DTRunData.hpp"
#include "RunData.hpp"

using RunKey = std::string;
using RunCounter = std::map<RunKey, RunData>;
using OldDeathCounter = std::map<RunKey, int>;
using DTNewRunEntries = std::vector<DTNewRunData>;

struct SaveHandlerLevelInfo {
  std::string currentLevelName;
  std::string currentLevelID;
  bool shouldLoad;
};

struct LevelInfoFromFileResult {
  std::string id;
  std::string name;
};

struct LevelTileInfo {
  std::string id;
  std::string name;
};

struct LevelSaveDataMetadata {
  int size;
  asp::SystemTime dataLastModified;
};

struct LevelIDParseResult {
  int id;
  GJLevelType type;
  bool isDaily;
  bool isGauntlet;
};

struct FetchSavedLevelResult {
  int id;
  GJLevelType type;
  GJGameLevel* level;
};

struct KeyedRunData {
  std::string run;
  float start = 0;
  float end = 0;
  int count = 0;
  int precision = 0;
  std::string parent;
};

struct SaveRunStats {
  int attempts;
  int completions;
};
