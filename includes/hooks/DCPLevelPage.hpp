#pragma once

#include "Geode/Geode.hpp"

using namespace geode::prelude;

#include "Geode/modify/LevelPage.hpp"
class $modify(DCPLevelPage, LevelPage) {
  bool init(GJGameLevel* level);
  void updateDynamicPage(GJGameLevel* level);

private:
  void updateNormalProgressLabel(GJGameLevel* level);
};
