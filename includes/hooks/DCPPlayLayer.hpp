#pragma once

#include "Geode/Geode.hpp"

#include "ui/components/RunCounterLabel.hpp"

using namespace geode::prelude;

inline constexpr std::string_view POPUP_STYLE_ANIMATED = "animated";
inline constexpr std::string_view POPUP_STYLE_FADE = "fade";
inline constexpr std::string_view POPUP_STYLE_FLAT = "flat";

#include "Geode/modify/PlayLayer.hpp"
class $modify(DCPPlayLayer, PlayLayer) {
  struct Fields {
    RunCounterLabel* label = nullptr;
    Label* bestLabel = nullptr;
    // Label* debugLabel = nullptr;

    float runStartPercent = 0;
    float runEndPercent = 0;
    float currentBest = 0;

    const float endScale = .65f;

    // bool isNoclipping = false;
    // CCObject* currentAttemptGameObject = nullptr;

    float percentageScale = 1.f;
    bool percentageScaleFetched = false;

    bool currentBestLabelUpdated = false;
    bool isPlatformer = false;

    // int debugUpdateCount = 0;
    bool quitRequested = false;
    bool onQuitCalled = false;

    ListenerHandle precisionListener;
    ListenerHandle showBestListener;
    Fields() {}
  };

  bool init(GJGameLevel* level, bool dontCreateObject);
  void onQuit();
  void onExit() override;
  void resetLevel() override;
  void destroyPlayer(PlayerObject* player, GameObject* gameObject) override;
  void levelComplete();
  void updateProgressbar();

  void removeLabel();
  RunCounterLabel* getEmptyLabel();
  RunCounterLabel* getPopupLabel(const std::string& runKey, const std::string& runLabelStr);
  void updateLabelText(const std::string& runKey, const std::string& runLabelStr);
  void spawnLabel(const std::string& runKey, const std::string& runLabelStr);
  void spawnLabel(RunCounterLabel* label);
  CCSequence* getPopupSequence(bool isParent);
  std::string getRunKey(const float& currentPercent, const float& maxClamp = 100.f);

  void updateCurrentBest();
  void fetchBestLabel();
  void updateBestPercentageLabel(int overridePrecision = -1);
  void fetchVanillaPercentageScale();
  void applyGoldenBestToVanillaPercentage();
  static float getActualCurrentPercent();

  void markQuitRequested();
  // void spawnDebugLabel();
  // void updateDebugLabel(const std::string& text);
};
