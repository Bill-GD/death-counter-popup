#include "hooks/DCPLevelSelectLayer.hpp"

#include "Geode/Geode.hpp"
#include "handlers/SaveHandler.hpp"
#include "handlers/settings/Settings.hpp"
#include "ui/DCPDataViewerButton.hpp"
#include "utils/Constants.hpp"
#include "utils/LevelUtils.hpp"

bool DCPLevelSelectLayer::init(const int page) {
  if (!LevelSelectLayer::init(page)) {
    return false;
  }

  m_fields->initialized = true;
  loadPageSave(page);

  if (Settings::popupButtonShown()) {
    const auto infoMenu = getChildByID("info-menu");
    if (!infoMenu) return true;

    const auto infoButton = infoMenu->getChildByID("info-button");
    if (!infoButton) return true;

    const auto dcpButton = DCPDataViewerButton::create(.525f);
    if (!dcpButton) return true;
    infoMenu->addChild(dcpButton);

    if (infoButton->isVisible()) {
      dcpButton->setPosition(
        {
          infoButton->getPositionX() - infoButton->getScaledContentWidth() - 5.f,
          infoButton->getPositionY(),
        }
      );
    } else {
      dcpButton->setPosition(infoButton->getPosition());
    }
    infoMenu->updateLayout();
  }

  return true;
}

void DCPLevelSelectLayer::keyBackClicked() {
  if (SaveHandler::isLevelSet()) SaveHandler::unsetLevel();
  LevelSelectLayer::keyBackClicked();
}

void DCPLevelSelectLayer::onBack(CCObject* sender) {
  if (SaveHandler::isLevelSet()) SaveHandler::unsetLevel();
  LevelSelectLayer::onBack(sender);
}

void DCPLevelSelectLayer::onExit() {
  if (SaveHandler::isLevelSet()) SaveHandler::unsetLevel();
  LevelSelectLayer::onExit();
}

void DCPLevelSelectLayer::scrollLayerMoved(const CCPoint position) {
  LevelSelectLayer::scrollLayerMoved(position);
  if (!m_fields->initialized || !m_scrollLayer) return;
  loadPageSave(m_scrollLayer->m_page);
}

void DCPLevelSelectLayer::loadPageSave(const int page) {
  const int currentPage = (page + Constants::LEVEL_SELECT_PAGES) % Constants::LEVEL_SELECT_PAGES;
  if (currentPage == m_fields->lastPage) return;
  m_fields->lastPage = currentPage;
  if (currentPage >= Constants::MAX_MAIN_LEVEL_ID) {
    SaveHandler::unsetLevel();
    return;
  }

  const auto levelID = fmt::format("{}-local", currentPage + 1);
  if (SaveHandler::isLevelSet(levelID)) return;

  const auto [_1, _2, level] = LevelUtils::getLevel(levelID);
  if (!level) return;
  SaveHandler::setLevel(level);
  SaveHandler::loadSaveData();
}
