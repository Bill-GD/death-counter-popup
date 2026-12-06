#include "hooks/DCPEditLevelLayer.hpp"

#include "Geode/Geode.hpp"
#include "handlers/SaveHandler.hpp"
#include "handlers/settings/Settings.hpp"
#include "ui/components/DCPDataViewerButton.hpp"

bool DCPEditLevelLayer::init(GJGameLevel* level) {
  if (!EditLevelLayer::init(level)) {
    return false;
  }

  SaveHandler::setLevel(level);
  if (level->m_levelType != GJLevelType::Main) {
    SaveHandler::loadSaveData();
  }

  if (Settings::popupButtonShown()) {
    const auto levelActionsMenu = getChildByID("level-actions-menu");
    if (!levelActionsMenu) return true;

    const auto dcpButton = DCPDataViewerButton::create(0.575f);
    if (!dcpButton) return true;

    levelActionsMenu->addChild(dcpButton);
    levelActionsMenu->updateLayout();
  }

  return true;
}

void DCPEditLevelLayer::onExit() {
  if (SaveHandler::isLevelSet()) SaveHandler::unsetLevel();
  EditLevelLayer::onExit();
}
