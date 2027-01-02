#include "ui/DCPDebugOverlay.hpp"

#include "handlers/LogHandler.hpp"
#include "handlers/SaveHandler.hpp"
#include "handlers/settings/Settings.hpp"

DCPDebugOverlay::~DCPDebugOverlay() {
  if (s_instance == this) s_instance = nullptr;
}

DCPDebugOverlay* DCPDebugOverlay::create() {
  if (s_instance) return nullptr;
  const auto ret = new DCPDebugOverlay();
  if (ret->init()) {
    ret->autorelease();
    s_instance = ret;
    return ret;
  }
  delete ret;
  return nullptr;
}

DCPDebugOverlay* DCPDebugOverlay::get() {
  return s_instance;
}

bool DCPDebugOverlay::init() {
  constexpr auto width = 100, height = 75;

  m_scrollLayer = ScrollLayer::create({width * .9f, height * .9f});
  const auto scrollSize = m_scrollLayer->getContentSize();
  m_scrollLayer->setAnchorPoint({.5f, .5f});

  const auto scrollbar = Scrollbar::create(m_scrollLayer);
  scrollbar->setAnchorPoint({1.f, .5f});
  scrollbar->setContentSize({4.f, scrollSize.height});

  m_debugLabel = Label::create("", "chatFont.fnt");
  m_debugLabel->setAnchorPoint({0.f, 0.f});
  m_debugLabel->setScale(m_labelScale);

  m_scrollLayer->m_contentLayer->setContentWidth(scrollSize.width);
  m_scrollLayer->m_contentLayer->addChildAtPosition(m_debugLabel, Anchor::BottomLeft);
  addChildAtPosition(scrollbar, Anchor::Right, {-2.f, 0});

  if (!DraggableOverlay::init({width, height}, m_scrollLayer, false)) return false;
  updateLayout();
  return true;
}

void DCPDebugOverlay::onClose(CCObject* object) {
  if (s_instance == this) s_instance = nullptr;
  DraggableOverlay::onClose(object);
}

void DCPDebugOverlay::updateContent() {
  if (!s_instance) return;
  s_instance->updateDebugText();
}

void DCPDebugOverlay::updateDebugText() {
  const auto [currentLevelName, currentLevelID, shouldLoad] = SaveHandler::getInternalInfo();

  const auto textContent = fmt::format(
    R"(level name: {}
level id: {}
load level: {}
merge source: {}
precision level: {})",
    currentLevelName,
    currentLevelID,
    shouldLoad,
    Settings::getMergeDataSource(),
    Settings::getLabelPrecision()
  );

  m_debugLabel->setText(textContent);

  if (m_scrollLayer) {
    const auto scrollHeight = m_scrollLayer->getContentHeight();
    const auto labelHeight = m_debugLabel->getContentHeight();
    const auto contentHeight = std::max(scrollHeight, labelHeight * m_labelScale);
    m_scrollLayer->m_contentLayer->setContentHeight(contentHeight);
    m_scrollLayer->m_contentLayer->updateLayout();
  }
}
