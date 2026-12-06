#include "hooks/DCPEndLevelLayer.hpp"

#include "hooks/DCPPlayLayer.hpp"

void DCPEndLevelLayer::onMenu(CCObject* sender) {
  if (const auto playLayer = PlayLayer::get(); playLayer->getUserFlag("km7dev.carousel-lists/from-lmlp")) {
    DCPPlayLayer::markQuitRequested();
  }
  EndLevelLayer::onMenu(sender);
}
