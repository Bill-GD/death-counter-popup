#pragma once

#include "Geode/Geode.hpp"

using namespace geode::prelude;

class Settings {
  static bool enabled;
  static bool goldenNewBest;
  static bool showForCompleted;
  static int labelPrecision;
  static int labelXPos;
  static int labelYPos;
  static int rotation;
  static float scale;
  static float opacity;
  static std::string popupStyle;
  static bool showBestPercentage;
  static bool alwaysShow;
  static bool includePercentage;
  static bool excludeGoldenForCount;
  static bool vanillaPercentageGoldenBest;
  static bool menuDecimalPercentage;
  static bool showPopupButton;
  static std::string mergeDataSource;
  static bool keepOwnLog;

  template <typename T>
  static void migrateSetting(const std::string_view oldKey, const std::string_view newKey) {
    if (
      auto& savedSettings = Mod::get()->getSavedSettingsData();
      !savedSettings.contains(newKey) && savedSettings.contains(oldKey)
    ) {
      if (const auto oldVal = savedSettings[oldKey].as<T>(); oldVal.isOk()) {
        Mod::get()->setSettingValue<T>(newKey, oldVal.unwrap());
      }
      savedSettings.erase(oldKey);
    }
  }

  static void migrateSettings();

public:
  static void init();
  static void addListeners();

  static void setEnable(bool value);
  static void setGoldenNewBest(bool value);
  static void setShowForCompleted(bool value);
  static void setLabelPrecision(int value);
  static void setLabelXPos(int value);
  static void setLabelYPos(int value);
  static void setRotation(int value);
  static void setScale(float value);
  static void setOpacity(float value);
  static void setPopupStyle(const std::string& value);
  static void setShowBestPercentage(bool value);
  static void setAlwaysShow(bool value);
  static void setIncludePercentage(bool value);
  static void setExcludeGoldenForCount(bool value);
  static void setVanillaPercentageGoldenBest(bool value);
  static void setMenuDecimalPercentage(bool value);
  static void setShowPopupButton(bool value);
  static void setMergeDataSource(const std::string& value);
  static void setKeepOwnLog(bool value);

  static bool isEnabled();
  static bool isNewBestGolden();
  static bool isShownForCompleted();
  static int getLabelPrecision();
  static CCPoint getLabelPosition();
  static int getRotation();
  static float getScale();
  static GLubyte getOpacity();
  static std::string getPopupStyle();
  static bool bestPercentageShown();
  static bool isAlwaysShown();
  static bool isPercentageIncluded();
  static bool isGoldenExcludedForCount();
  static bool isVanillaPercentageGoldenBest();
  static bool isMenuPercentageDecimal();
  static bool popupButtonShown();
  static std::string getMergeDataSource();
  static bool isKeepingOwnLog();
};
