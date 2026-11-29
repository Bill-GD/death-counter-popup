#pragma once

using namespace geode::prelude;

class RunCounterLabel : public CCNode {
  Label* m_runLabel = nullptr;
  Label* m_countLabel = nullptr;

protected:
  bool init(const std::string& runText, const std::string& countText, float opacity, float scale, bool goldenNewBest);

public:
  static RunCounterLabel* create(const std::string& runText, const std::string& countText, float opacity, float scale, bool goldenNewBest);
  void updateLabel(const std::string& runText, const std::string& countText, bool useGoldFont);
};
