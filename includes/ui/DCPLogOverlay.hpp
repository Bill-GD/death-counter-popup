#pragma once

#include "components/DraggableOverlay.hpp"

using namespace geode::prelude;

class DCPLogOverlay : public DraggableOverlay {
  static inline DCPLogOverlay* s_instance = nullptr;

  const float m_labelScale = .4f;

  Label* m_logLabel = nullptr;
  ScrollLayer* m_scrollLayer = nullptr;
  std::string m_logText;

  void updateScroll();

protected:
  ~DCPLogOverlay() override;
  bool init() override;
  void onClose(CCObject*) override;

public:
  static DCPLogOverlay* create();
  static DCPLogOverlay* get();
  static void updateLog(const std::string& logStr);
  void loadLog();
};
