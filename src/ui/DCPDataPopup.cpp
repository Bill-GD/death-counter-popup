#include "ui/DCPDataPopup.hpp"

#include "ui/components/LeftPanel.hpp"
#include "ui/components/RightPanel.hpp"

inline constexpr float LEFT_RATIO = 12.f / 5.f;
inline constexpr float RIGHT_RATIO = 12.f / 7.f;

DCPDataPopup* DCPDataPopup::create() {
  const auto ret = new DCPDataPopup();
  if (ret->init()) {
    ret->autorelease();
    return ret;
  }

  delete ret;
  return nullptr;
}

bool DCPDataPopup::init() {
  if (!Popup::init(440.f, 280.f)) {
    return false;
  }

  setID("all-data-viewer");
  setTitle("Run Counter Data Viewer");

  setAnchorPoint({.5f, .5f});

  const auto contentSize = m_mainLayer->getScaledContentSize();

  const float leftWidth = contentSize.width / LEFT_RATIO - 15.f;
  const float rightWidth = contentSize.width / RIGHT_RATIO - 15.f;
  const float panelHeight = contentSize.height - 120.f;
  constexpr float controlHeight = 35.f;
  constexpr float panelGap = 15.f;

  m_leftPanel = LeftPanel::create(leftWidth, controlHeight, panelHeight, panelGap);
  m_leftPanel->setAnchorPoint({0.f, .5f});

  m_rightPanel = RightPanel::create(rightWidth, controlHeight, panelHeight, panelGap);
  m_rightPanel->setAnchorPoint({1.f, .5f});

  m_mainLayer->addChildAtPosition(m_leftPanel, Anchor::Left, {10.f, -5.f});
  m_mainLayer->addChildAtPosition(m_rightPanel, Anchor::Right, {-10.f, -5.f});
  m_mainLayer->updateLayout();

  const auto infoMenu = CCMenu::create();
  infoMenu->setAnchorPoint({.5f, .5f});
  infoMenu->setContentSize(contentSize);

  const auto infoButton = InfoAlertButton::create(
    "General Data Viewer",
    R"(Shows list of saved levels, can filter by name or ID (similar but different from level ID).
<cy>Play button</c>: open the level page unless it's incomplete daily/weekly which is locked with demon keys.
<cy>ID button</c>: load the info for the current level (requires opening a level first).
<cy>Stat button</c>: show saved data of selected level.
<cy>Delete button</c>: delete the selected level saved data.)",
    1.f
  );

  const auto reloadSprite = CCSprite::createWithSpriteFrameName("GJ_getSongInfoBtn_001.png");
  reloadSprite->setScale(.9f);
  const auto reloadButton = CCMenuItemSpriteExtra::create(
    reloadSprite,
    this,
    menu_selector(DCPDataPopup::onReload)
  );

  const auto settingsSprite = CCSprite::createWithSpriteFrameName("GJ_optionsBtn_001.png");
  settingsSprite->setScale(.7f);
  const auto settingsButton = CCMenuItemSpriteExtra::create(
    settingsSprite,
    this,
    menu_selector(DCPDataPopup::onSettingsOpen)
  );

  infoMenu->addChildAtPosition(infoButton, Anchor::TopRight);
  infoMenu->addChildAtPosition(reloadButton, Anchor::BottomLeft);
  infoMenu->addChildAtPosition(settingsButton, Anchor::BottomRight);
  m_mainLayer->addChildAtPosition(infoMenu, Anchor::Center);

  return true;
}

void DCPDataPopup::onLevelSelected(const std::string& levelID) const {
  if (!m_rightPanel) return;
  m_rightPanel->loadLevelInfo(levelID);
}

void DCPDataPopup::onReload(CCObject*) {
  m_rightPanel->unloadLevelInfo();
  m_leftPanel->loadLevelList();
}

void DCPDataPopup::onSettingsOpen(CCObject*) {
  openSettingsPopup(Mod::get());
}

void DCPDataPopup::load() const {
  if (!m_leftPanel) return;

  m_leftPanel->setOnSelectedCallback([this](const std::string& levelID) { onLevelSelected(levelID); });
  m_leftPanel->loadLevelList();
}

void DCPDataPopup::closePopup() {
  const auto dataPopup = typeinfo_cast<DCPDataPopup*>(
    CCDirector::sharedDirector()->getRunningScene()->getChildByIDRecursive("all-data-viewer")
  );
  if (!dataPopup) return;
  dataPopup->m_closeBtn->activate();
}
