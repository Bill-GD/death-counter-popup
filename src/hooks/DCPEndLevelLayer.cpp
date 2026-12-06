#include "hooks/DCPEndLevelLayer.hpp"

#include "hooks/DCPPlayLayer.hpp"

void DCPEndLevelLayer::onMenu(CCObject* sender) {
  const auto playLayer = static_cast<DCPPlayLayer*>(PlayLayer::get());
  playLayer->markQuitRequested();
  EndLevelLayer::onMenu(sender);
}
