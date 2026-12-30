#include "ui/components/DraggableOverlay.hpp"

bool DraggableOverlay::init(const CCSize& size, CCNode* content, const bool dragOnContent) {
  if (!CCLayer::init()) return false;

  m_dragOnContent = dragOnContent;

  setAnchorPoint({0.f, 0.f});
  setTouchEnabled(true);
  ignoreAnchorPointForPosition(false);
  scheduleUpdate();
  setZOrder(10000);
  setContentSize(size + CCSize{0.f, 10.f});

  const auto scaledSize = getScaledContentSize();

  const auto background = CCScale9Sprite::create("GJ_square05.png");
  background->setContentSize(scaledSize);
  background->setOpacity(static_cast<GLubyte>(.7f * 255));

  m_transformLabel = Label::create(
    getLabelText(),
    "bigFont.fnt"
  );
  m_transformLabel->setAnchorPoint({.5f, 1.f});
  m_transformLabel->setScale(.2f);

  const auto closeMenu = CCMenu::create();
  const auto closeSprite = CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png");
  closeSprite->setScale(.35f);
  const auto closeButton = CCMenuItemSpriteExtra::create(
    closeSprite,
    this,
    menu_selector(DraggableOverlay::onClose)
  );
  closeMenu->addChild(closeButton);

  addChildAtPosition(background, Anchor::Center);
  addChildAtPosition(m_transformLabel, Anchor::Top, {0.f, -2.5f});
  addChildAtPosition(closeMenu, Anchor::TopLeft, {2.f, -2.f});

  if (content) {
    m_content = content;
    addChildAtPosition(content, Anchor::Center, {0, -5.f});
  }

  return true;
}

std::string DraggableOverlay::getLabelText() {
  const auto size = getScaledContentSize();
  const auto position = getPosition();
  return fmt::format("{}x{}@({},{})", size.width, size.height, std::trunc(position.x), std::trunc(position.y));
}

void DraggableOverlay::onClose(CCObject*) {
  removeFromParent();
}

bool DraggableOverlay::isWithinDragArea(const CCPoint& touchPoint) {
  const auto touch = convertToNodeSpace(touchPoint);
  const auto [width, height] = getContentSize();

  if (touch.x <= 0 || touch.x >= width || touch.y <= 0 || touch.y >= height) {
    return false;
  }

  if (m_content && !m_dragOnContent) {
    const auto pos = m_content->getPosition();
    const auto size = m_content->getContentSize();

    const auto left = pos.x - size.width * m_content->getAnchorPoint().x;
    const auto bottom = pos.y - size.height * m_content->getAnchorPoint().y;

    const bool insideContent =
      touch.x >= left && touch.x <= left + size.width &&
      touch.y >= bottom && touch.y <= bottom + size.height;

    if (insideContent) return false;
  }

  return true;
}

bool DraggableOverlay::ccTouchBegan(CCTouch* touch, CCEvent* event) {
  const auto touchLocation = touch->getLocation();

  if (!isWithinDragArea(touchLocation)) return false;

  m_dragDistance = getPosition() - touchLocation;
  return true;
}

void DraggableOverlay::ccTouchMoved(CCTouch* touch, CCEvent* event) {
  setPosition(touch->getLocation() + m_dragDistance);
  m_transformLabel->setText(getLabelText());
}

void DraggableOverlay::registerWithTouchDispatcher() {
  CCTouchDispatcher::get()->addTargetedDelegate(this, -100, true);
}
