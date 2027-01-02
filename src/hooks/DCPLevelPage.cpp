#include "hooks/DCPLevelPage.hpp"

#include "Geode/Geode.hpp"
#include "handlers/SaveHandler.hpp"
#include "utils/LevelUtils.hpp"

bool DCPLevelPage::init(GJGameLevel* level) {
  LevelPage::init(level);
  updateNormalProgressLabel(level);
  return true;
}

void DCPLevelPage::updateDynamicPage(GJGameLevel* level) {
  LevelPage::updateDynamicPage(level);
  updateNormalProgressLabel(level);
}

void DCPLevelPage::updateNormalProgressLabel(GJGameLevel* level) {
  if (!Settings::isMenuPercentageDecimal()) return;
  if (!m_normalProgressLabel) return;

  const auto currentBest = LevelUtils::getCurrentBest(level);
  const auto percent = LevelUtils::getKeyByPrecision(
    LevelUtils::formatPercent(currentBest),
    Settings::getLabelPrecision()
  );

  m_normalProgressLabel->setString(fmt::format("{}%", percent).c_str());
}
