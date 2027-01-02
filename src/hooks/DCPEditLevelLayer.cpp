#include "hooks/DCPEditLevelLayer.hpp"

#include "Geode/Geode.hpp"
#include "handlers/SaveHandler.hpp"
#include "handlers/settings/Settings.hpp"
#include "ui/DCPDataViewerButton.hpp"
#include "utils/LevelUtils.hpp"

bool DCPEditLevelLayer::init(GJGameLevel* level) {
  if (!EditLevelLayer::init(level)) {
    return false;
  }

  if (!SaveHandler::isLevelSet(LevelUtils::getLevelID(level))) {
    SaveHandler::setLevel(level);
    SaveHandler::loadSaveData();
  }

  if (Settings::popupButtonShown()) {
    const auto levelActionsMenu = getChildByID("level-actions-menu");
    if (!levelActionsMenu) return true;

    const auto dcpButton = DCPDataViewerButton::create(.575f);
    if (!dcpButton) return true;

    levelActionsMenu->addChild(dcpButton);
    levelActionsMenu->updateLayout();
  }

  return true;
}

void DCPEditLevelLayer::onBack(CCObject* sender) {
  if (SaveHandler::isLevelSet()) SaveHandler::unsetLevel();
  EditLevelLayer::onBack(sender);
}
