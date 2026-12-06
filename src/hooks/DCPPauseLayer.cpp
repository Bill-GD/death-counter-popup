#include "hooks/DCPPauseLayer.hpp"

#include "handlers/SaveHandler.hpp"
#include "handlers/settings/Settings.hpp"
#include "hooks/DCPPlayLayer.hpp"
#include "utils/LevelUtils.hpp"
#include "ui/components/DCPDataViewerButton.hpp"

void DCPPauseLayer::customSetup() {
  PauseLayer::customSetup();

  if (Settings::isPauseMenuPercentageDecimal()) {
    const auto normalProgressNode = m_mainLayer->getChildByID("normal-progress-label");
    const auto bestLabelNode = m_mainLayer->getChildByID("best-label");
    if (!normalProgressNode && !bestLabelNode) return;

    const auto normalProgressLabel = typeinfo_cast<CCLabelBMFont*>(normalProgressNode);
    const auto bestLabel = typeinfo_cast<CCLabelBMFont*>(bestLabelNode);
    const auto sourceLabel = normalProgressLabel ? normalProgressLabel : bestLabel;
    if (!sourceLabel) return;

    const float savedBest = SaveHandler::getSavedCurrentBest();

    const auto [labelPrefix, labelPercent] = Utils::splitOnce(sourceLabel->getString(), ' ');
    const auto percentStr = labelPercent.empty() ? labelPrefix : labelPercent;
    const auto percentNumStr = Utils::splitOnce(percentStr, '%').first;
    const auto parseRes = utils::numFromString<float>(percentNumStr);
    if (parseRes.isErr()) return;

    const float levelBest = parseRes.unwrap();
    const auto currentBest = savedBest <= 0.f || savedBest > levelBest + 1 ? levelBest : savedBest;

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

    const auto dcpButton = DCPDataViewerButton::create(0.575f);
    if (!dcpButton) return;

    sideMenu->addChild(dcpButton);
    sideMenu->updateLayout();
  }
}

void DCPPauseLayer::onQuit(CCObject* sender) {
  if (const auto playLayer = PlayLayer::get(); playLayer->getUserFlag("km7dev.carousel-lists/from-lmlp")) {
    DCPPlayLayer::markQuitRequested();
  }
  PauseLayer::onQuit(sender);
}
