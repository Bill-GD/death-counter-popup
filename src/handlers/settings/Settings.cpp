#include "handlers/settings/Settings.hpp"

#include "ui/DCPDebugOverlay.hpp"

using namespace geode::prelude;

bool Settings::enabled{};
bool Settings::goldenNewBest{};
bool Settings::showForCompleted{};
int Settings::labelPrecision{};
int Settings::labelXPos{};
int Settings::labelYPos{};
int Settings::rotation{};
float Settings::scale{};
float Settings::opacity{};
std::string Settings::popupStyle{};
bool Settings::showBestPercentage{};
bool Settings::alwaysShow{};
bool Settings::includePercentage{};
bool Settings::excludeGoldenForCount{};
bool Settings::vanillaPercentageGoldenBest{};
bool Settings::menuDecimalPercentage{};
bool Settings::showPopupButton{};
std::string Settings::mergeDataSource{};
bool Settings::keepOwnLog{};

void Settings::migrateSettings() {
  migrateSetting<bool>("pause-menu-decimal-percentage", "menu-progress-decimal-percentage");
}

void Settings::init() {
  migrateSettings();

  enabled = Mod::get()->getSettingValue<bool>("enable");
  goldenNewBest = Mod::get()->getSettingValue<bool>("gold-new-best");
  showForCompleted = Mod::get()->getSettingValue<bool>("show-for-completed");
  labelPrecision = Mod::get()->getSettingValue<int>("label-precision");
  labelXPos = Mod::get()->getSettingValue<int>("x-position");
  labelYPos = Mod::get()->getSettingValue<int>("y-position");
  rotation = Mod::get()->getSettingValue<int>("rotation");
  scale = Mod::get()->getSettingValue<float>("scale");
  opacity = Mod::get()->getSettingValue<float>("opacity");
  popupStyle = Mod::get()->getSettingValue<std::string>("popup-style");
  showBestPercentage = Mod::get()->getSettingValue<bool>("show-best-in-percentage");
  alwaysShow = Mod::get()->getSettingValue<bool>("always-show");
  includePercentage = Mod::get()->getSettingValue<bool>("include-percentage");
  excludeGoldenForCount = Mod::get()->getSettingValue<bool>("exclude-golden-for-count");
  vanillaPercentageGoldenBest = Mod::get()->getSettingValue<bool>("vanilla-percentage-golden-best");
  menuDecimalPercentage = Mod::get()->getSettingValue<bool>("menu-progress-decimal-percentage");
  showPopupButton = Mod::get()->getSettingValue<bool>("show-popup-button");
  mergeDataSource = Mod::get()->getSettingValue<std::string>("merge-data-source");
  keepOwnLog = Mod::get()->getSettingValue<bool>("keep-own-log");
}

void Settings::addListeners() {
  listenForSettingChanges<bool>("enable", setEnable);
  listenForSettingChanges<bool>("gold-new-best", setGoldenNewBest);
  listenForSettingChanges<bool>("show-for-completed", setShowForCompleted);
  listenForSettingChanges<int>("label-precision", setLabelPrecision);
  listenForSettingChanges<int>("x-position", setLabelXPos);
  listenForSettingChanges<int>("y-position", setLabelYPos);
  listenForSettingChanges<int>("rotation", setRotation);
  listenForSettingChanges<float>("scale", setScale);
  listenForSettingChanges<float>("opacity", setOpacity);
  listenForSettingChanges<std::string>("popup-style", setPopupStyle);
  listenForSettingChanges<bool>("show-best-in-percentage", setShowBestPercentage);
  listenForSettingChanges<bool>("always-show", setAlwaysShow);
  listenForSettingChanges<bool>("include-percentage", setIncludePercentage);
  listenForSettingChanges<bool>("exclude-golden-for-count", setExcludeGoldenForCount);
  listenForSettingChanges<bool>("vanilla-percentage-golden-best", setVanillaPercentageGoldenBest);
  listenForSettingChanges<bool>("menu-progress-decimal-percentage", setMenuDecimalPercentage);
  listenForSettingChanges<bool>("show-popup-button", setShowPopupButton);
  listenForSettingChanges<std::string>("merge-data-source", setMergeDataSource);
  listenForSettingChanges<bool>("keep-own-log", setKeepOwnLog);
}

void Settings::setEnable(const bool value) { enabled = value; }
void Settings::setGoldenNewBest(const bool value) { goldenNewBest = value; }
void Settings::setShowForCompleted(const bool value) { showForCompleted = value; }
void Settings::setLabelPrecision(const int value) { labelPrecision = value; DCPDebugOverlay::updateContent(); }
void Settings::setLabelXPos(const int value) { labelXPos = value; }
void Settings::setLabelYPos(const int value) { labelYPos = value; }
void Settings::setRotation(const int value) { rotation = value; }
void Settings::setScale(const float value) { scale = value; }
void Settings::setOpacity(const float value) { opacity = value; }
void Settings::setPopupStyle(const std::string& value) { popupStyle = value; }
void Settings::setShowBestPercentage(const bool value) { showBestPercentage = value; }
void Settings::setAlwaysShow(const bool value) { alwaysShow = value; }
void Settings::setIncludePercentage(const bool value) { includePercentage = value; }
void Settings::setExcludeGoldenForCount(const bool value) { excludeGoldenForCount = value; }
void Settings::setVanillaPercentageGoldenBest(const bool value) { vanillaPercentageGoldenBest = value; }
void Settings::setMenuDecimalPercentage(const bool value) { menuDecimalPercentage = value; }
void Settings::setShowPopupButton(const bool value) { showPopupButton = value; }
void Settings::setMergeDataSource(const std::string& value) { mergeDataSource = value; DCPDebugOverlay::updateContent(); }
void Settings::setKeepOwnLog(const bool value) { keepOwnLog = value; }
bool Settings::isEnabled() { return enabled; }
bool Settings::isNewBestGolden() { return goldenNewBest; }
bool Settings::isShownForCompleted() { return showForCompleted; }
int Settings::getLabelPrecision() { return labelPrecision; }
CCPoint Settings::getLabelPosition() { return {static_cast<float>(labelXPos), static_cast<float>(labelYPos)}; }
int Settings::getRotation() { return rotation; }
float Settings::getScale() { return scale; }
GLubyte Settings::getOpacity() { return static_cast<GLubyte>(opacity * 255); }
std::string Settings::getPopupStyle() { return popupStyle; }
bool Settings::bestPercentageShown() { return showBestPercentage; }
bool Settings::isAlwaysShown() { return alwaysShow; }
bool Settings::isPercentageIncluded() { return includePercentage; }
bool Settings::isGoldenExcludedForCount() { return excludeGoldenForCount; }
bool Settings::isVanillaPercentageGoldenBest() { return vanillaPercentageGoldenBest; }
bool Settings::isMenuPercentageDecimal() { return menuDecimalPercentage; }
bool Settings::popupButtonShown() { return showPopupButton; }
std::string Settings::getMergeDataSource() { return mergeDataSource; }
bool Settings::isKeepingOwnLog() { return keepOwnLog; }
