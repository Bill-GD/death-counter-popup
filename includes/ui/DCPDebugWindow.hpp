#pragma once

#include "Geode/Geode.hpp"

using namespace geode::prelude;

class DCPDebugWindow : public CCLayer {
  Label* m_label;

protected:
  bool init();
	bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
	void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
	void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
	void ccTouchCancelled(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;

public:
  static DCPDebugWindow* create();
  void update();
};