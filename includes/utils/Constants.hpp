#pragma once

class Constants {
public:
  /// Manually updated to match settings
  static constexpr int MAX_PRECISION = 3;

  /// Scaling difference with normal font "bigFont.fnt"
  static constexpr float GOLD_FONT_SCALE_OFFSET = .15f;

  /// Page count in main level select, update when new page is added
  static constexpr int LEVEL_SELECT_PAGES = 24;

  /// Update when new level is added
  static constexpr int MAX_MAIN_LEVEL_ID = 22;
};