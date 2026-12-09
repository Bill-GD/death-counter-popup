#include "ui/components/DraggableOverlay.hpp"

bool DraggableOverlay::init(CCNode* content) {
  if (!CCLayer::init()) return false;

  setAnchorPoint({.5f, .5f});
  setTouchEnabled(true);
  ignoreAnchorPointForPosition(false);
  scheduleUpdate();
  setZOrder(10000);
  setContentSize({150, 100});

  const auto size = getScaledContentSize();

  const auto background = CCScale9Sprite::create("GJ_square05.png");
  background->setContentSize(size);
  background->setOpacity(static_cast<GLubyte>(.7f * 255));

  m_transformLabel = Label::create(
    getLabelText(),
    "bigFont.fnt"
  );
  m_transformLabel->setAnchorPoint({.5f, 1.f});
  m_transformLabel->setScale(.25f);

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
    const auto labelHeight = m_transformLabel->getContentHeight();
    content->setContentSize({size.width - 2.5f, size.height - labelHeight - 2.5f});
    addChildAtPosition(content, Anchor::Center, {0, -labelHeight});
  }

  return true;
}

DraggableOverlay* DraggableOverlay::create(CCNode* content) {
  const auto ret = new DraggableOverlay();
  if (ret->init(content)) {
    ret->autorelease();
    return ret;
  }
  delete ret;
  return nullptr;
}

std::string DraggableOverlay::getLabelText() {
  const auto size = getScaledContentSize();
  const auto position = getPosition();
  return fmt::format("{}x{}@({},{})", size.height, size.width, std::trunc(position.x), std::trunc(position.y));
}

void DraggableOverlay::onClose(CCObject*) {
  removeFromParent();
}

bool DraggableOverlay::isWithinBox(const CCPoint& other) {
  const auto local = convertToNodeSpace(other);
  const auto [width, height] = getContentSize();
  return width > local.x && local.x > 0 && height > local.y && local.y > 0;
}

bool DraggableOverlay::ccTouchBegan(CCTouch* touch, CCEvent* event) {
  const auto touchLocation = touch->getLocation();

  if (!isWithinBox(touchLocation)) return false;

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
