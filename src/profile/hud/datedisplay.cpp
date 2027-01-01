#include "datedisplay.h"
#include "../profile_internal.h"
#include "../../log.h"
#include "../../renderer/renderer.h"
#include "../../hud/rne/datedisplay.h"

namespace Impacto {
namespace Profile {

using namespace Impacto::DateDisplay;

void DateDisplay::ConfigureImpl() {
  EnsurePushMemberOfType("DateDisplay", LUA_TTABLE);

  const auto type = EnsureGetMember<DateDisplayType>("Type");

  if (type == DateDisplayType::RNE) {
    Impacto::DateDisplay::Implementation = new Impacto::RNE::DateDisplay;
  }

  GetMemberArray<Sprite>(std::span(MonthNumSprites, NumSpriteCount),
                         "MonthNumSprites");
  GetMemberArray<Sprite>(std::span(DayNumSprites, NumSpriteCount),
                         "DayNumSprites");
  GetMemberArray<Sprite>(std::span(YearNumSprites, NumSpriteCount),
                         "YearNumSprites");
  GetMemberArray<Sprite>(std::span(WeekSprites, WeekSpriteCount),
                         "WeekSprites");

  MDSeparatorSprite = EnsureGetMember<Sprite>("MDSeparatorSprite");
  DYSeparatorSprite = EnsureGetMember<Sprite>("DYSeparatorSprite");
  OpenBracketSprite = EnsureGetMember<Sprite>("OpenBracketSprite");
  CloseBracketSprite = EnsureGetMember<Sprite>("CloseBracketSprite");
  BackgroundSprite = EnsureGetMember<Sprite>("BackgroundSprite");

  BackgroundStartPos = EnsureGetMember<glm::vec2>("BackgroundStartPos");
  BackgroundEndPos = EnsureGetMember<glm::vec2>("BackgroundEndPos");
  DateStartX = EnsureGetMember<float>("DateStartX");
  YearWeekY = EnsureGetMember<float>("YearWeekY");
  MonthDayY = EnsureGetMember<float>("MonthDayY");
  Spacing = EnsureGetMember<float>("Spacing");
  FadeInDuration = EnsureGetMember<float>("FadeInDuration");
  FadeOutDuration = EnsureGetMember<float>("FadeOutDuration");

  Pop();
}

}  // namespace Profile
}  // namespace Impacto