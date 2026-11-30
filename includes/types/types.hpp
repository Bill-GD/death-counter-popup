#pragma once

#include "RunData.hpp"

typedef std::string RunKey;
typedef std::map<RunKey, RunData> DeathCounter;
typedef std::map<RunKey, int> OldDeathCounter;

struct LevelInfoFromFileResult {
  std::string id;
  std::string name;
};
