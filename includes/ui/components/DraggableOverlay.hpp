#pragma once

#include "Geode/Geode.hpp"

using namespace geode::prelude;

class DraggableOverlay : public CCLayer {
  Label* m_transformLabel = nullptr;
  CCPoint m_dragDistance = {0, 0};

  std::string getLabelText();
  void onClose(CCObject*);
  bool isWithinBox(const CCPoint& other);

protected:
  bool init(CCNode* content);
  bool ccTouchBegan(CCTouch* touch, CCEvent* event) override;
  void ccTouchMoved(CCTouch* touch, CCEvent* event) override;
  void registerWithTouchDispatcher() override;

public:
  static DraggableOverlay* create(CCNode* content);
};
