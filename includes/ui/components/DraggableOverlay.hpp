#pragma once

#include "Geode/Geode.hpp"

using namespace geode::prelude;

class DraggableOverlay : public CCLayer {
  Label* m_transformLabel = nullptr;
  CCPoint m_dragDistance = {0, 0};
  CCNode* m_content = nullptr;
  bool m_dragOnContent = true;

  std::string getLabelText();
  bool isWithinDragArea(const CCPoint& touchPoint);

protected:
  bool init(const CCSize& size, CCNode* content, bool dragOnContent);
  bool ccTouchBegan(CCTouch* touch, CCEvent* event) override;
  void ccTouchMoved(CCTouch* touch, CCEvent* event) override;
  void registerWithTouchDispatcher() override;

  virtual void onClose(CCObject*);
};
