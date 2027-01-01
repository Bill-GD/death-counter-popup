#pragma once

#include "components/DraggableOverlay.hpp"

using namespace geode::prelude;

class DCPDebugOverlay : public DraggableOverlay {
  static inline DCPDebugOverlay* s_instance = nullptr;

  const float m_labelScale = .4f;

  Label* m_debugLabel = nullptr;
  ScrollLayer* m_scrollLayer = nullptr;

protected:
  ~DCPDebugOverlay() override;
  bool init() override;
  void onClose(CCObject*) override;

public:
  static DCPDebugOverlay* create();
  static DCPDebugOverlay* get();
  static void updateContent();
  void updateDebugText();
};
