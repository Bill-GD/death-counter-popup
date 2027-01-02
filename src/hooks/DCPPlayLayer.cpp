#include "hooks/DCPPlayLayer.hpp"

#include "Geode/Geode.hpp"
#include "handlers/LogHandler.hpp"
#include "handlers/SaveHandler.hpp"
#include "handlers/settings/Settings.hpp"
#include "ui/components/RunCounterLabel.hpp"
#include "utils/Constants.hpp"
#include "utils/LevelUtils.hpp"

using namespace geode::prelude;

bool DCPPlayLayer::init(GJGameLevel* level, const bool dontCreateObject) {
  // fallback for modded layers not going through vanilla layers
  if (!SaveHandler::isLevelSet()) {
    SaveHandler::setLevel(level);
    SaveHandler::loadSaveData();
  }

  m_fields->isPlatformer = level->isPlatformer();
  if (!m_fields->isPlatformer) {
    m_fields->currentBest = LevelUtils::getCurrentBest(level);
    SaveHandler::saveCurrentBest(m_fields->currentBest);
  }

  const auto res = PlayLayer::init(level, dontCreateObject);

  if (m_fields->isPlatformer) return res;

  if (Settings::isAlwaysShown()) spawnLabel(getEmptyLabel());
  m_fields->runStartPercent = getActualCurrentPercent();

  if (!m_fields->isPlatformer) {
    m_fields->precisionListener = SettingChangedEventV3(Mod::get(), "label-precision").listen(
      [this](const std::shared_ptr<SettingV3>& setting) {
        if (const auto intSetting = typeinfo_pointer_cast<IntSettingV3>(setting)) {
          m_fields->currentBestLabelUpdated = false;
          updateBestPercentageLabel(static_cast<int>(intSetting->getValue()));
        }
      }
    );
    m_fields->showBestListener = SettingChangedEventV3(Mod::get(), "show-best-in-percentage").listen(
      [this](const std::shared_ptr<SettingV3>& setting) {
        if (const auto boolSetting = typeinfo_pointer_cast<BoolSettingV3>(setting)) {
          if (boolSetting->getValue() && !m_fields->bestLabel) fetchBestLabel();
          m_fields->currentBestLabelUpdated = false;
          updateBestPercentageLabel();
        }
      }
    );
  }
  return res;
}

void DCPPlayLayer::onQuit() {
  if (!m_fields->isPlatformer) SaveHandler::saveData();
  if (SaveHandler::isLevelSet()) SaveHandler::unsetLevel();
  m_fields->onQuitCalled = true;
  PlayLayer::onQuit();
}

void DCPPlayLayer::onExit() {
  if (m_fields->quitRequested && !m_fields->onQuitCalled) {
    if (!m_fields->isPlatformer) SaveHandler::saveData();
    if (SaveHandler::isLevelSet()) SaveHandler::unsetLevel();
    m_fields->quitRequested = false;
  }
  PlayLayer::onExit();
}

void DCPPlayLayer::resetLevel() {
  PlayLayer::resetLevel();
  if (m_fields->isPlatformer) return;

  m_fields->runStartPercent = getActualCurrentPercent();
}

void DCPPlayLayer::destroyPlayer(PlayerObject* player, GameObject* gameObject) {
  PlayLayer::destroyPlayer(player, gameObject);
  if (m_fields->isPlatformer || !player->m_isDead) return;

  const auto actualPercent = getActualCurrentPercent();
  const auto runKey = getRunKey(actualPercent, 99.999900f);
  m_fields->runEndPercent = actualPercent;
  SaveHandler::incrementRun(runKey);

  if (LevelUtils::isLevelCompleted(m_level) && !Settings::isShownForCompleted()) return;

  const auto precisionRunKey = LevelUtils::getKeyByPrecision(runKey, Settings::getLabelPrecision());
  const auto runLabelStr = Settings::isPercentageIncluded()
                             ? LevelUtils::addPercentageSymbol(precisionRunKey)
                             : precisionRunKey;

  if (Settings::isAlwaysShown()) {
    updateLabelText(precisionRunKey, runLabelStr);
  } else {
    spawnLabel(precisionRunKey, runLabelStr);
  }
  updateCurrentBest();
}

void DCPPlayLayer::levelComplete() {
  if (m_fields->isPlatformer) {
    PlayLayer::levelComplete();
    return;
  }

  const auto runKey = getRunKey(100.f);
  m_fields->runEndPercent = 100.f;
  SaveHandler::incrementRun(runKey);

  auto shouldShow = true;
  if (LevelUtils::isLevelCompleted(m_level) && !Settings::isShownForCompleted()) shouldShow = false;

  PlayLayer::levelComplete();

  const auto precisionRunKey = LevelUtils::getKeyByPrecision(runKey, Settings::getLabelPrecision());
  const auto runLabelStr = Settings::isPercentageIncluded()
                             ? LevelUtils::addPercentageSymbol(precisionRunKey)
                             : precisionRunKey;

  if (Settings::isAlwaysShown()) {
    updateLabelText(precisionRunKey, runLabelStr);
  } else if (shouldShow) {
    spawnLabel(precisionRunKey, runLabelStr);
  }
  updateCurrentBest();
}

void DCPPlayLayer::updateProgressbar() {
  PlayLayer::updateProgressbar();
  if (m_fields->isPlatformer) return;

  fetchVanillaPercentageScale();
  applyGoldenBestToVanillaPercentage();

  if (Settings::bestPercentageShown()) {
    fetchBestLabel();
    updateBestPercentageLabel();
  }
}

// void DCPPlayLayer::checkNoclipping(const PlayerObject* player, GameObject* gameObject) {
//   static int calls = 0;
//   LogHandler::info(
//     "DCP call #{}: object={}, stored={}, dead={}, noclip={}, initObject={}",
//     ++calls,
//     static_cast<void*>(gameObject),
//     static_cast<void*>(m_fields->attemptDeathObject),
//     player->m_isDead,
//     m_fields->isNoclipping,
//     static_cast<void*>(m_fields->initialDeathCheckObject)
//   );
//
//   if (!m_fields->initialDeathCheckObject) {
//     m_fields->initialDeathCheckObject = gameObject;
//     return;
//   }
//   if (gameObject == m_fields->initialDeathCheckObject) return;
//   updateDebugLabel(fmt::format("noclip: {}", m_fields->isNoclipping));
//   if (m_fields->isNoclipping) return;
//
//   if (!m_fields->attemptDeathObject) m_fields->attemptDeathObject = gameObject;
//
//   if (!player->m_isDead
//     && !m_levelEndAnimationStarted
//     && !m_fields->isNoclipping
//     && gameObject != m_fields->attemptDeathObject
//   ) {
//     m_fields->isNoclipping = true;
//   }
// }

void DCPPlayLayer::removeLabel() {
  if (!m_fields->label) return;

  m_fields->label->removeFromParent();
  m_fields->label = nullptr;
}

RunCounterLabel* DCPPlayLayer::getEmptyLabel() {
  return RunCounterLabel::create("(none)", "", Settings::getOpacity(), m_fields->endScale, false);
}

RunCounterLabel* DCPPlayLayer::getPopupLabel(const std::string& runKey, const std::string& runLabelStr) {
  const auto isRun = runKey.contains('-');
  const auto isNewBest = !isRun && m_fields->runEndPercent > m_fields->currentBest;
  const auto useGoldFont = isNewBest && Settings::isNewBestGolden();

  return RunCounterLabel::create(
    runLabelStr,
    fmt::format("x{}", SaveHandler::getRunCount(runKey)),
    0.f,
    0.f,
    useGoldFont
  );
}

void DCPPlayLayer::updateLabelText(const std::string& runKey, const std::string& runLabelStr) {
  if (!m_fields->label) {
    if (Settings::isAlwaysShown()) spawnLabel(getEmptyLabel());
    else return;
  }

  const auto isRun = runKey.contains('-');
  const auto isNewBest = !isRun && m_fields->runEndPercent > m_fields->currentBest;
  const auto useGoldFont = isNewBest && Settings::isNewBestGolden();

  m_fields->label->updateLabel(
    runLabelStr,
    fmt::format("x{}", SaveHandler::getRunCount(runKey)),
    useGoldFont
  );
}

void DCPPlayLayer::spawnLabel(const std::string& runKey, const std::string& runLabelStr) {
  if (!Settings::isEnabled() || Settings::isAlwaysShown()) return;

  removeLabel();
  m_fields->label = getPopupLabel(runKey, runLabelStr);
  getChildByID("UILayer")->addChild(m_fields->label);

  m_fields->label->runAction(getPopupSequence(true));
  m_fields->label->getChildByID("run-label")->runAction(getPopupSequence(false));
  m_fields->label->getChildByID("count-label")->runAction(getPopupSequence(false));

  LogHandler::info("Spawned label: ({}), {}°", m_fields->label->getPosition(), m_fields->label->getRotation());
}

void DCPPlayLayer::spawnLabel(RunCounterLabel* label) {
  if (!Settings::isAlwaysShown()) return;

  removeLabel();
  m_fields->label = label;
  getChildByID("UILayer")->addChild(m_fields->label);

  LogHandler::info(
    "Spawned persistent label: ({}), {}°", m_fields->label->getPosition(), m_fields->label->getRotation()
  );
}

CCSequence* DCPPlayLayer::getPopupSequence(const bool isParent) {
  const std::string popupStyle = Settings::getPopupStyle();

  if (popupStyle == POPUP_STYLE_ANIMATED) {
    if (isParent) {
      return CCSequence::create(
        CCEaseBackOut::create(CCScaleTo::create(.15f, 1.25f)),
        CCEaseBackOut::create(CCScaleTo::create(.2f, m_fields->endScale)),
        CCDelayTime::create(1.85f),
        CCScaleTo::create(.25f, 0.f),
        CCCallFunc::create(this, callfunc_selector(DCPPlayLayer::removeLabel)),
        nullptr
      );
    }
    return CCSequence::create(
      CCFadeTo::create(0.f, Settings::getOpacity()),
      CCDelayTime::create(2.5f),
      nullptr
    );
  }

  if (popupStyle == POPUP_STYLE_FADE) {
    if (isParent) {
      return CCSequence::create(
        CCScaleTo::create(0.f, m_fields->endScale),
        CCDelayTime::create(2.5f),
        CCCallFunc::create(this, callfunc_selector(DCPPlayLayer::removeLabel)),
        nullptr
      );
    }
    return CCSequence::create(
      CCFadeTo::create(.15f, Settings::getOpacity()),
      CCDelayTime::create(1.95f),
      CCFadeTo::create(.4f, 0),
      nullptr
    );
  }

  // flat or invalid
  if (isParent) {
    return CCSequence::create(
      CCScaleTo::create(0.f, m_fields->endScale),
      CCDelayTime::create(2.5f),
      CCCallFunc::create(this, callfunc_selector(DCPPlayLayer::removeLabel)),
      nullptr
    );
  }
  return CCSequence::create(
    CCFadeTo::create(0.f, Settings::getOpacity()),
    CCDelayTime::create(2.5f),
    nullptr
  );
}

std::string DCPPlayLayer::getRunKey(const float& currentPercent, const float& maxClamp) {
  std::string runKey;
  if (m_fields->runStartPercent > 0.f) {
    runKey = LevelUtils::formatPercent(m_fields->runStartPercent, maxClamp) + "-";
  }
  runKey += LevelUtils::formatPercent(currentPercent, maxClamp);
  return runKey;
}

void DCPPlayLayer::updateCurrentBest() {
  if (m_fields->runStartPercent > 0.f) return;
  if (m_fields->runEndPercent > m_fields->currentBest) {
    m_fields->currentBest = m_fields->runEndPercent;
    SaveHandler::saveCurrentBest(m_fields->runEndPercent);

    m_fields->currentBestLabelUpdated = false;
    updateBestPercentageLabel();
  }
}

void DCPPlayLayer::fetchBestLabel() {
  if (!Settings::bestPercentageShown() || !m_percentageLabel) return;

  if (
    const auto bestLabelNode = getChildByID("best-percentage-label");
    !bestLabelNode
  ) {
    m_fields->bestLabel = Label::create("", "bigFont.fnt");
    m_fields->bestLabel->setID("best-percentage-label");
    m_fields->bestLabel->setScale(m_fields->percentageScale * .45f);
    m_fields->bestLabel->setAnchorPoint({.5f, 1.f});
    m_fields->bestLabel->setZOrder(m_percentageLabel->getZOrder());
    addChild(m_fields->bestLabel);
  } else if (m_fields->bestLabel != bestLabelNode) {
    m_fields->bestLabel = typeinfo_cast<Label*>(bestLabelNode);
  }

  const auto windowWidth = CCDirector::get()->getWinSize().width;
  m_fields->bestLabel->setPosition({windowWidth / 2, m_percentageLabel->getPositionY() - 10});
}

void DCPPlayLayer::updateBestPercentageLabel(const int overridePrecision) {
  if (
    !m_percentageLabel ||
    !m_fields->bestLabel ||
    m_fields->currentBestLabelUpdated
  ) {
    return;
  }

  const auto shouldShow = Settings::bestPercentageShown();
  const auto precision = overridePrecision > -1 ? overridePrecision : Settings::getLabelPrecision();

  m_fields->bestLabel->setOpacity(shouldShow ? 255 : 0);

  if (shouldShow) {
    m_fields->bestLabel->setText(
      fmt::format(
        "Best: {}%",
        LevelUtils::getKeyByPrecision(
          LevelUtils::formatPercent(m_fields->currentBest),
          precision
        )
      )
    );
  }
  m_fields->currentBestLabelUpdated = true;
}

void DCPPlayLayer::fetchVanillaPercentageScale() {
  if (m_fields->percentageScaleFetched || !m_percentageLabel) {
    return;
  }
  m_fields->percentageScale = m_percentageLabel->getScale();
  m_fields->percentageScaleFetched = true;
}

void DCPPlayLayer::applyGoldenBestToVanillaPercentage() {
  if (!m_percentageLabel) return;

  if (
    !Settings::isVanillaPercentageGoldenBest() ||
    m_fields->runStartPercent > 0 ||
    getActualCurrentPercent() <= m_fields->currentBest
  ) {
    m_percentageLabel->setFntFile("bigFont.fnt");
    m_percentageLabel->setScale(m_fields->percentageScale);
  } else {
    m_percentageLabel->setFntFile("goldFont.fnt");
    m_percentageLabel->setScale(m_fields->percentageScale + Constants::GOLD_FONT_SCALE_OFFSET);
  }
}

// shout out to eclipse mod (i think) for figuring out timestamp is level frame count (240)
// which solves the issue when level has end trigger
float DCPPlayLayer::getActualCurrentPercent() {
  const auto game = GJBaseGameLayer::get();
  float percent;

  if (game->m_level->m_timestamp > 0) {
    percent = static_cast<float>(game->m_gameState.m_levelTime * 240.f) / game->m_level->m_timestamp * 100.f;
  } else {
    percent = game->m_player1->getPositionX() / game->m_levelLength * 100.f;
  }
  return percent;
}

void DCPPlayLayer::markQuitRequested() {
  m_fields->quitRequested = true;
}

// void DCPPlayLayer::spawnDebugLabel() {
//   if (m_fields->debugLabel) return;
//   m_fields->debugLabel = Label::create("", "bigFont.fnt");
//   m_fields->debugLabel->setID("best-percentage-label");
//   m_fields->debugLabel->setAnchorPoint({0.f, .5f});
//   m_fields->debugLabel->setAnchorPoint({0.f, 0.f});
//   m_fields->debugLabel->setScale(.5f);
//   m_fields->debugLabel->setPosition({0.f, 0.f});
//   this->getChildByID("UILayer")->addChild(m_fields->debugLabel);
// }
//
// void DCPPlayLayer::updateDebugLabel(const std::string& text) {
//   if (!m_fields->debugLabel) return;
//   m_fields->debugLabel->setText(fmt::format("#{}: {}", ++m_fields->debugUpdateCount, text));
//   LogHandler::info("{}", text);
// }
