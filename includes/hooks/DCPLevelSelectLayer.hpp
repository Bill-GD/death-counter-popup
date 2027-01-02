#pragma once

#include "Geode/Geode.hpp"

using namespace geode::prelude;

#include "Geode/modify/LevelSelectLayer.hpp"
class $modify(DCPLevelSelectLayer, LevelSelectLayer) {
  struct Fields {
    int lastPage = -1;
  };

  bool init(int page);
  void onBack(CCObject* sender);
  void onExit() override;
  void scrollLayerMoved(CCPoint position) override;

private:
  void loadCurrentPageSave();
};
