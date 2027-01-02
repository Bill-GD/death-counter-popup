#include "hooks/DCPPauseLayer.hpp"

#include "handlers/SaveHandler.hpp"
#include "handlers/settings/Settings.hpp"
#include "hooks/DCPPlayLayer.hpp"
#include "utils/LevelUtils.hpp"
#include "ui/DCPDataViewerButton.hpp"

void DCPPauseLayer::customSetup() {
  PauseLayer::customSetup();

  if (Settings::isMenuPercentageDecimal()) {
    const auto normalProgressNode = m_mainLayer->getChildByID("normal-progress-label");
    const auto bestLabelNode = m_mainLayer->getChildByID("best-label");
    if (!normalProgressNode && !bestLabelNode) return;

    const auto normalProgressLabel = typeinfo_cast<CCLabelBMFont*>(normalProgressNode);
    const auto bestLabel = typeinfo_cast<CCLabelBMFont*>(bestLabelNode);
    if (!normalProgressLabel && !bestLabel) return;

    const auto playLayer = PlayLayer::get();
    if (!playLayer || !playLayer->m_level) return;

    const auto currentBest = LevelUtils::getCurrentBest(playLayer->m_level);
    const auto percent = LevelUtils::getKeyByPrecision(
      LevelUtils::formatPercent(currentBest),
      Settings::getLabelPrecision()
    );

    if (normalProgressLabel) {
      normalProgressLabel->setString(fmt::format("{}%", percent).c_str());
    }

    if (bestLabel) {
      bestLabel->setString(fmt::format("Best: {}%", percent).c_str());
    }
  }

  if (Settings::popupButtonShown()) {
    const auto sideMenu = m_mainLayer->getChildByID("left-button-menu");
    if (!sideMenu) return;

    const auto dcpButton = DCPDataViewerButton::create(.575f);
    if (!dcpButton) return;

    sideMenu->addChild(dcpButton);
    sideMenu->updateLayout();
  }
}

void DCPPauseLayer::onQuit(CCObject* sender) {
  const auto playLayer = static_cast<DCPPlayLayer*>(PlayLayer::get());
  playLayer->markQuitRequested();
  PauseLayer::onQuit(sender);
}
