#pragma once

#include "Geode/Geode.hpp"

using namespace geode::prelude;

class DraggableWindow : public CCLayer {
  Label* m_transformLabel = nullptr;

protected:
  bool init(CCNode* content);
  bool ccTouchBegan(CCTouch* touch, CCEvent* event) override;
  void ccTouchMoved(CCTouch* touch, CCEvent* event) override;
  void ccTouchEnded(CCTouch* touch, CCEvent* event) override;
  void ccTouchCancelled(CCTouch* touch, CCEvent* event) override;

public:
  static DraggableWindow* create(CCNode* content);
  void update();
};
