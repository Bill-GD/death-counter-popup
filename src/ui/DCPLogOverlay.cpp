#include "ui/DCPLogOverlay.hpp"

#include "handlers/LogHandler.hpp"
#include "handlers/settings/Settings.hpp"

DCPLogOverlay::~DCPLogOverlay() {
  if (s_instance == this) s_instance = nullptr;
}

DCPLogOverlay* DCPLogOverlay::create() {
  if (s_instance) return nullptr;
  const auto ret = new DCPLogOverlay();
  if (ret->init()) {
    ret->autorelease();
    s_instance = ret;
    return ret;
  }
  delete ret;
  return nullptr;
}

DCPLogOverlay* DCPLogOverlay::get() {
  return s_instance;
}

bool DCPLogOverlay::init() {
  constexpr auto width = 225, height = 100;

  m_scrollLayer = ScrollLayer::create({width * .95f, height * .9f});
  const auto scrollSize = m_scrollLayer->getContentSize();
  m_scrollLayer->setAnchorPoint({.5f, .5f});

  const auto scrollbar = Scrollbar::create(m_scrollLayer);
  scrollbar->setAnchorPoint({1.f, .5f});
  scrollbar->setContentSize({4.f, scrollSize.height});

  m_logLabel = Label::create("", "chatFont.fnt");
  m_logLabel->setAnchorPoint({0.f, 0.f});
  m_logLabel->setScale(m_labelScale);

  m_scrollLayer->m_contentLayer->setContentWidth(scrollSize.width);
  m_scrollLayer->m_contentLayer->addChildAtPosition(m_logLabel, Anchor::BottomLeft);
  addChildAtPosition(scrollbar, Anchor::Right, {-2.f, 0});

  if (!DraggableOverlay::init({width, height}, m_scrollLayer, false)) return false;
  updateLayout();
  return true;
}

void DCPLogOverlay::onClose(CCObject* object) {
  if (s_instance == this) s_instance = nullptr;
  DraggableOverlay::onClose(object);
}

void DCPLogOverlay::updateScroll() {
  if (!m_scrollLayer) return;
  const auto scrollHeight = m_scrollLayer->getContentHeight();
  const auto labelHeight = m_logLabel->getContentHeight();
  const auto contentHeight = std::max(scrollHeight, labelHeight * m_labelScale);
  m_scrollLayer->m_contentLayer->setContentHeight(contentHeight);
  m_scrollLayer->m_contentLayer->updateLayout();
}

void DCPLogOverlay::updateLog(const std::string& logStr) {
  if (!s_instance) return;
  s_instance->m_logText += logStr + '\n';
  s_instance->m_logLabel->setText(s_instance->m_logText);
  s_instance->updateScroll();
}

void DCPLogOverlay::loadLog() {
  if (!Settings::isKeepingOwnLog()) {
    m_logText.clear();
    m_logLabel->setText("Enable \"Keep own log\" in mod settings to record logs.");
    updateScroll();
    return;
  }
  m_logText = LogHandler::getLog();
  m_logLabel->setText(m_logText);
  updateScroll();
}
