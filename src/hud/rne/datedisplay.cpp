#include "datedisplay.h"

#include "../../profile/scriptvars.h"
#include "../../mem.h"
#include "../../renderer/renderer.h"
#include "../../profile/hud/datedisplay.h"

#include <ctime>

namespace Impacto {
namespace RNE {

using namespace Impacto::Profile::ScriptVars;

void DateDisplay::Update(float dt) {
  FadeAnimation.Update(dt);
  if (FadeAnimation.IsOut()) {
    if (ScrWork[LR_DATE] != 0 && GetFlag(SF_DATEDISPLAY)) {
      FadeAnimation.StartIn();
      Year = (ScrWork[LR_DATE] / 10000);
      Month = (ScrWork[LR_DATE] - 10000 * Year) / 100;
      Day = (ScrWork[LR_DATE] - 10000 * Year) % 100;
      Week = CurrentDateTime().tm_wday;
    }
  } else if (FadeAnimation.IsIn() && !GetFlag(SF_DATEDISPLAY)) {
    FadeAnimation.StartOut();
  }
}

void DateDisplay::Render() {
  if (FadeAnimation.IsOut()) return;
  if (FadeAnimation.Progress > 0.0f) {
    float smoothedFade = glm::smoothstep(0.0f, 1.0f, FadeAnimation.Progress);

    glm::vec4 col(1.0f);
    col.a = smoothedFade;

    const auto& dateDisplay = Profile::DateDisplay::Get();
    Renderer->DrawSprite(dateDisplay.BackgroundSprite,
                         glm::mix(dateDisplay.BackgroundStartPos,
                                  dateDisplay.BackgroundEndPos, smoothedFade),
                         col);

    glm::vec2 pos(dateDisplay.DateStartX, dateDisplay.YearWeekY);
    Renderer->DrawSprite(dateDisplay.CloseBracketSprite, pos, col);

    pos.x -= dateDisplay.WeekSprites[Week].ScaledWidth() + dateDisplay.Spacing;
    Renderer->DrawSprite(dateDisplay.WeekSprites[Week], pos, col);

    pos.x -= dateDisplay.OpenBracketSprite.ScaledWidth() + dateDisplay.Spacing;
    Renderer->DrawSprite(dateDisplay.OpenBracketSprite, pos, col);

    pos.x -= dateDisplay.YearNumSprites[Year % 10].ScaledWidth();
    Renderer->DrawSprite(dateDisplay.YearNumSprites[Year % 10], pos, col);
    pos.x -= dateDisplay.YearNumSprites[Year / 10].ScaledWidth();
    Renderer->DrawSprite(dateDisplay.YearNumSprites[Year / 10], pos, col);
    pos.x -= dateDisplay.YearNumSprites[0].ScaledWidth();
    Renderer->DrawSprite(dateDisplay.YearNumSprites[0], pos, col);
    pos.x -= dateDisplay.YearNumSprites[2].ScaledWidth();
    Renderer->DrawSprite(dateDisplay.YearNumSprites[2], pos, col);

    pos.x -= dateDisplay.DYSeparatorSprite.ScaledWidth();
    Renderer->DrawSprite(dateDisplay.DYSeparatorSprite, pos, col);

    pos.y = dateDisplay.MonthDayY;
    pos.x -=
        dateDisplay.DayNumSprites[Day % 10].ScaledWidth() + dateDisplay.Spacing;
    Renderer->DrawSprite(dateDisplay.DayNumSprites[Day % 10], pos, col);
    pos.x -= dateDisplay.DayNumSprites[Day / 10].ScaledWidth();
    Renderer->DrawSprite(dateDisplay.DayNumSprites[Day / 10], pos, col);

    pos.x -= dateDisplay.MDSeparatorSprite.ScaledWidth();
    Renderer->DrawSprite(dateDisplay.MDSeparatorSprite, pos, col);

    pos.x -= dateDisplay.MonthNumSprites[Month % 10].ScaledWidth() +
             dateDisplay.Spacing;
    Renderer->DrawSprite(dateDisplay.MonthNumSprites[Month % 10], pos, col);
    if (Month / 10 != 0) {
      pos.x -= dateDisplay.MonthNumSprites[Month / 10].ScaledWidth();
      Renderer->DrawSprite(dateDisplay.MonthNumSprites[Month / 10], pos, col);
    }
  }
}

}  // namespace RNE
}  // namespace Impacto