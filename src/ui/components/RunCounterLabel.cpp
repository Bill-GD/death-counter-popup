#include "ui/components/RunCounterLabel.hpp"

#include "handlers/settings/Settings.hpp"
#include "utils/Constants.hpp"

RunCounterLabel* RunCounterLabel::create(
  const std::string& runText,
  const std::string& countText,
  const float opacity,
  const float scale,
  const bool goldenNewBest
) {
  const auto ret = new RunCounterLabel();
  if (ret->init(runText, countText, opacity, scale, goldenNewBest)) {
    ret->autorelease();
    return ret;
  }

  delete ret;
  return nullptr;
}

void RunCounterLabel::updateLabel(const std::string& runText, const std::string& countText, const bool useGoldFont) {
  const auto labelScale = Settings::getScale() + (useGoldFont ? Constants::GOLD_FONT_SCALE_OFFSET : 0.f);
  const auto font = useGoldFont ? "goldFont.fnt" : "bigFont.fnt";

  m_runLabel->setText(runText);
  m_runLabel->setFont(font);
  m_runLabel->setScale(labelScale);
  m_runLabel->setOpacity(Settings::getOpacity());

  m_countLabel->setText(countText);
  if (Settings::isGoldenExcludedForCount() && useGoldFont) m_countLabel->setFont("bigFont.fnt");
  else m_countLabel->setFont(font);
  m_countLabel->setScale(labelScale * 0.7f);
  m_countLabel->setOpacity(Settings::getOpacity());

  m_countLabel->setPositionX(m_runLabel->getScaledContentWidth());
  setContentSize(
    {
      m_runLabel->getScaledContentWidth() + m_countLabel->getScaledContentWidth(),
      std::max(
        m_runLabel->getScaledContentHeight(),
        m_countLabel->getScaledContentHeight()
      )
    }
  );

  setPosition(Settings::getLabelPosition());
  setRotation(static_cast<float>(Settings::getRotation()));
}

bool RunCounterLabel::init(
  const std::string& runText,
  const std::string& countText,
  const float opacity,
  const float scale,
  const bool goldenNewBest
) {
  if (!CCNode::init()) {
    return false;
  }

  const auto labelScale = Settings::getScale() + (goldenNewBest ? 0.35f : 0.f);
  const auto font = goldenNewBest ? "goldFont.fnt" : "bigFont.fnt";

  m_runLabel = Label::create(runText, font);
  m_runLabel->setID("RunLabel");
  m_runLabel->setOpacity(opacity);
  m_runLabel->setAnchorPoint({0.f, 0.f});
  m_runLabel->setScale(labelScale);

  m_countLabel = Label::create(countText, font);
  m_countLabel->setID("CountLabel");
  m_countLabel->setOpacity(opacity);
  m_countLabel->setAnchorPoint({0.f, 0.f});
  m_countLabel->setScale(labelScale * 0.7f);

  addChild(m_runLabel);
  addChild(m_countLabel);

  m_runLabel->setPosition(0.f, 0.f);
  m_countLabel->setPosition(m_runLabel->getScaledContentWidth(), 0.f);

  setContentSize(
    {
      m_runLabel->getScaledContentWidth() + m_countLabel->getScaledContentWidth(),
      std::max(
        m_runLabel->getScaledContentHeight(),
        m_countLabel->getScaledContentHeight()
      )
    }
  );

  setID("RunCounterLabel");
  setPosition(Settings::getLabelPosition());
  setRotation(static_cast<float>(Settings::getRotation()));
  setScale(scale);
  setAnchorPoint({0.5f, 0.5f});

  return true;
}
