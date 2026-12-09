#include "ui/components/DraggableWindow.hpp"

bool DraggableWindow::init(CCNode* content) {
  if (!CCLayer::init()) return false;

  setAnchorPoint({.5f, .5f});
  setTouchEnabled(true);
  ignoreAnchorPointForPosition(false);
  
  const auto size = getScaledContentSize();
  const auto position = getPosition();
  m_transformLabel = Label::create(
    fmt::format("{}x{}@({},{})", size.height, size.width, position.x, position.y),
    "bigFont.fnt"
  );
  m_transformLabel->setScale(.25f);
  addChildAtPosition(m_transformLabel, Anchor::Top);

  if (content) {
    const auto labelHeight = m_transformLabel->getContentHeight();
    content->setContentSize({size.width, size.height - labelHeight});
    addChildAtPosition(content, Anchor::Center, {0, -labelHeight});
  }

  return true;
}

DraggableWindow* DraggableWindow::create(CCNode* content) {
  const auto ret = new DraggableWindow();
  if (ret->init(content)) {
    ret->autorelease();
    return ret;
  }
  delete ret;
  return nullptr;
}

bool DraggableWindow::ccTouchBegan(CCTouch* touch, CCEvent* event) {
  return false;
}

void DraggableWindow::ccTouchMoved(CCTouch* touch, CCEvent* event) {
}

void DraggableWindow::ccTouchEnded(CCTouch* touch, CCEvent* event) {
}

void DraggableWindow::ccTouchCancelled(CCTouch* touch, CCEvent* event) {
}

void DraggableWindow::update() {
}
