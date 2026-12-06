#pragma once

#include "Geode/Geode.hpp"

using namespace geode::prelude;

#include "Geode/modify/EndLevelLayer.hpp"
class $modify(DCPEndLevelLayer, EndLevelLayer) {
  void onMenu(CCObject* sender);
};
