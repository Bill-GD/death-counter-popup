#include "hooks/DCPPauseLayer.hpp"

#include "handlers/settings/Settings.hpp"
#include "ui/components/DCPDataViewerButton.hpp"

void DCPPauseLayer::customSetup() {
  PauseLayer::customSetup();

  if (Settings::popupButtonShown()) {
    const auto sideMenu = m_mainLayer->getChildByID("left-button-menu");
    if (!sideMenu) return;

    const auto dcpButton = DCPDataViewerButton::create(0.575f);
    if (!dcpButton) return;

    sideMenu->addChild(dcpButton);
    sideMenu->updateLayout();
  }
}
