#pragma once

#include "../sprites.h"
#include "../../hud/datedisplay.h"
#include "../profilebase.h"

namespace Impacto {
namespace Profile {
class DateDisplay : public ProfileBase<DateDisplay> {
 public:
  static int constexpr NumSpriteCount = 10;
  static int constexpr WeekSpriteCount = 7;

  Sprite MonthNumSprites[NumSpriteCount];
  Sprite DayNumSprites[NumSpriteCount];
  Sprite YearNumSprites[NumSpriteCount];
  Sprite WeekSprites[WeekSpriteCount];

  Sprite MDSeparatorSprite;
  Sprite DYSeparatorSprite;
  Sprite OpenBracketSprite;
  Sprite CloseBracketSprite;
  Sprite BackgroundSprite;

  glm::vec2 BackgroundStartPos{};
  glm::vec2 BackgroundEndPos{};
  float DateStartX{};
  float YearWeekY{};
  float MonthDayY{};
  float Spacing{};
  float FadeInDuration{};
  float FadeOutDuration{};

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto