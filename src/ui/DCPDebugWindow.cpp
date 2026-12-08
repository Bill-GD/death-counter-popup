#include "ui/DCPDebugWindow.hpp"

bool DCPDebugWindow::init() {
  if (!CCLayer::init()) return false;
  setAnchorPoint({.5f, .5f});
  setTouchEnabled(true);
  ignoreAnchorPointForPosition(false);

  m_label = Label::create("", "bigFont.fnt");
  m_label->setAnchorPoint({0.f, 1.f});
  m_label->setScale(.5f);
  addChildAtPosition(m_label, Anchor::TopLeft);
}

DCPDebugWindow* DCPDebugWindow::create() {
  auto ret = new DCPDebugWindow();
  if (ret->init()) {
    ret->autorelease();
    return ret;
  }
  delete ret;
  return nullptr;
}

bool DCPDebugWindow::ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
  return false;
}

void DCPDebugWindow::ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
}

void DCPDebugWindow::ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
}

void DCPDebugWindow::ccTouchCancelled(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
}

void DCPDebugWindow::update() {
}
