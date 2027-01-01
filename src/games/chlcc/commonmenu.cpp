#include "commonmenu.h"

#include "../../renderer/renderer.h"
#include "../../profile/games/chlcc/commonmenu.h"
#include "../../vm/interface/input.h"
#include "../../profile/scriptvars.h"
#include "../../profile/game.h"
#include "../../background2d.h"

namespace Impacto {
namespace UI {
namespace CHLCC {

using namespace Impacto::Profile::ScriptVars;
using namespace Impacto::Vm::Interface;

CommonMenu::CommonMenu(bool canGoFromSysMenu) {
  TitleFade.Direction = AnimationDirection::In;
  TitleFade.LoopMode = AnimationLoopMode::Stop;
  const auto& commonMenu = Profile::CHLCC::CommonMenu::Get();
  TitleFade.DurationIn = commonMenu.TitleFadeInDuration;
  TitleFade.DurationOut = commonMenu.TitleFadeOutDuration;

  // FromSystemMenuTransition if nullopt if canGoFromSysMenu == false
  if (canGoFromSysMenu) {
    FromSystemMenuTransition = Animation();
    FromSystemMenuTransition->Direction = AnimationDirection::In;
    FromSystemMenuTransition->LoopMode = AnimationLoopMode::Stop;
    FromSystemMenuTransition->DurationIn = commonMenu.TitleFadeInDuration;
    FromSystemMenuTransition->DurationOut = commonMenu.TitleFadeOutDuration;
  }
}

bool CommonMenu::ShouldHide(int menuFlag, MenuState state,
                            bool checkSystemMenuCHG) {
  const int sysMenuCt = ScrWork[SW_SYSMENUCT];
  const bool menuStartedClosing = MenuStartedClosing();

  bool CHGCheck = false;
  if (checkSystemMenuCHG) {
    const int systemMenuCHG = ScrWork[SW_SYSTEMMENUCHG];
    CHGCheck = sysMenuCt == 10000 && systemMenuCHG != 0 && systemMenuCHG != 64;
  }

  return ((!GetFlag(menuFlag) || sysMenuCt < 10000 || CHGCheck) &&
          state == Shown) ||
         (menuStartedClosing && state != Hidden);
}

bool CommonMenu::ShouldShow(int menuFlag, MenuState state) const {
  const int sysMenuCt = ScrWork[SW_SYSMENUCT];
  return GetFlag(menuFlag) && sysMenuCt > 0 && state == Hidden;
}

bool CommonMenu::MenuStartedClosing() {
  const int sysMenuCt = ScrWork[SW_SYSMENUCT];
  const bool startedClosing =
      LastSystemMenuCounter == 10000 && sysMenuCt < LastSystemMenuCounter;
  LastSystemMenuCounter = sysMenuCt;
  return startedClosing;
}

void CommonMenu::DrawSubmenu(uint32_t backgroundColor,
                             const Sprite& currentCircleSprite,
                             const Sprite& menuTitleSprite,
                             float menuTitleAngle, bool drawLeftTitle) {
  const bool fullDraw = !GetFlag(SF_SYSTEMMENU);
  // Those elements should not be drawn when sub menu is open from sys menu, sys
  // menu will draw them
  if (fullDraw) {
    if (MenuTransition.IsIn()) {
      Renderer->DrawQuad(RectF(0.0f, 0.0f, Profile::Game::Get().DesignWidth,
                               Profile::Game::Get().DesignHeight),
                         RgbIntToFloat(backgroundColor));
    } else {
      DrawCircles(currentCircleSprite);
    }

    DrawErin();
    DrawRedBar();
  }

  DrawRightTitle(menuTitleSprite, menuTitleAngle);
  if (fullDraw) {
    DrawBackgroundFilter();
  }
  // For menus with no left title or the when title is drawn over something else
  if (drawLeftTitle) {
    DrawLeftTitle(menuTitleSprite);
  }
}

void CommonMenu::DrawSysMenu(glm::vec4 backgroundColor,
                             const Sprite& currentCircleSprite,
                             const Sprite& menuTitleSprite,
                             float menuTitleAngle) {
  if (MenuTransition.IsIn()) {
    Renderer->DrawQuad(RectF(0.0f, 0.0f, Profile::Game::Get().DesignWidth,
                             Profile::Game::Get().DesignHeight),
                       backgroundColor);
  } else {
    DrawCircles(currentCircleSprite);
  }

  DrawErin();
  DrawRedBar();

  DrawRightTitle(menuTitleSprite, menuTitleAngle);
  DrawBackgroundFilter();
}

void CommonMenu::DrawCircles(const Sprite& currentCircleSprite) const {
  const auto& commonMenu = Profile::CHLCC::CommonMenu::Get();
  float y = commonMenu.CircleStartPosition.y;
  int resetCounter = 0;
  // Give the whole range that mimics ScrWork[SW_SYSMENUCT] given that the
  // duration is totalframes/60
  float progress =
      MenuTransition.Progress * commonMenu.MenuTransitionDuration * 60.0f;
  const float scaleMultiplier = currentCircleSprite.ScaledHeight() / 106.0f;
  for (int line = 0; line < 4; line++) {
    int counter = resetCounter;
    float x = commonMenu.CircleStartPosition.x;
    for (int col = 0; col < 7; col++) {
      if (counter + 1 <= progress) {
        float scale = (progress - (counter + 1.0f)) * 16.0f;
        scale = std::min(scale, 320.0f) * scaleMultiplier;
        Renderer->DrawSprite(
            currentCircleSprite,
            RectF(x + (currentCircleSprite.ScaledWidth() - scale) / 2.0f,
                  y + (currentCircleSprite.ScaledHeight() - scale) / 2.0f,
                  scale, scale));
        x += commonMenu.CircleOffset;
      }
      counter += 2;
    }
    y += commonMenu.CircleOffset;
    resetCounter += 2;
  }
}

void CommonMenu::DrawRedBar() const {
  const auto& commonMenu = Profile::CHLCC::CommonMenu::Get();
  if (MenuTransition.IsIn()) {
    Renderer->DrawSprite(commonMenu.InitialRedBarSprite,
                         commonMenu.InitialRedBarPosition);
  } else if (MenuTransition.Progress > 0.70f) {
    // Give the whole range that mimics ScrWork[SW_SYSMENUCT] given that the
    // duration is totalframes/60
    const float progress =
        MenuTransition.Progress * commonMenu.MenuTransitionDuration * 60.0f;
    const float pixelPerAdvanceLeft =
        commonMenu.RedBarBaseX * (progress - 47.0f) / 17.0f;
    Sprite redBarSprite = commonMenu.InitialRedBarSprite;
    glm::vec2 redBarPosition = commonMenu.InitialRedBarPosition;
    redBarSprite.Bounds.X = commonMenu.RedBarDivision - pixelPerAdvanceLeft;
    redBarSprite.Bounds.Width = pixelPerAdvanceLeft;
    redBarPosition.x = commonMenu.RedBarBaseX - pixelPerAdvanceLeft;
    Renderer->DrawSprite(redBarSprite, redBarPosition);
    const float pixelPerAdvanceRight = 13.0f * (progress - 47.0f);
    redBarSprite.Bounds.X = commonMenu.RedBarDivision;
    redBarSprite.Bounds.Width = pixelPerAdvanceRight;
    redBarPosition = commonMenu.RightRedBarPosition;
    Renderer->DrawSprite(redBarSprite, redBarPosition);
  }
}

void CommonMenu::DrawButtonPrompt(const ButtonPrompt& buttonPrompt,
                                  glm::vec2 buttonPromptPos,
                                  std::optional<Animation> animation) {
  const Animation promptAnimation = animation.value_or(MenuTransition);
  const auto& commonMenu = Profile::CHLCC::CommonMenu::Get();
  const float startProgress = commonMenu.ButtonPromptAnimationStartTime /
                              commonMenu.MenuTransitionDuration;
  const float progressDuration = commonMenu.ButtonPromptAnimationDuration /
                                 commonMenu.MenuTransitionDuration;
  const float endProgress = startProgress + progressDuration;
  if (promptAnimation.Progress >= endProgress) {
    UI::DrawButtonPrompt(buttonPrompt, buttonPromptPos);
  } else if (promptAnimation.Progress >= startProgress) {
    const float progress =
        (promptAnimation.Progress - startProgress) / progressDuration;
    UI::DrawButtonPrompt(buttonPrompt,
                         glm::mix(commonMenu.ButtonPromptStartPosition,
                                  buttonPromptPos, progress));
  }
}

void CommonMenu::DrawErin() const {
  const auto& commonMenu = Profile::CHLCC::CommonMenu::Get();
  float y = commonMenu.ErinPosition.y;
  if (MenuTransition.Progress < 0.78f) {
    y = commonMenu.ErinSprite.Bounds.Height;
    if (MenuTransition.Progress > 0.22f) {
      // Approximation from the original function, which was a bigger mess
      y = glm::mix(
          -19.0f, Profile::Game::Get().DesignHeight + commonMenu.ErinPosition.y,
          0.998938f -
              0.998267f * sin(3.97835f - 3.27549f * MenuTransition.Progress));
    }
  }
  Renderer->DrawSprite(commonMenu.ErinSprite,
                       glm::vec2(commonMenu.ErinPosition.x, y));
}

void CommonMenu::DrawRightTitle(const Sprite& titleSprite,
                                float titleAngle) const {
  if (MenuTransition.Progress > 0.34f) {
    Renderer->DrawSprite(Profile::CHLCC::CommonMenu::Get().RedBarLabel,
                         RedTitleLabelPos);

    const CornersQuad titleDest = titleSprite.ScaledBounds()
                                      .RotateAroundCenter(titleAngle)
                                      .Translate(RightTitlePos);
    Renderer->DrawSprite(titleSprite, titleDest);
  }
}

void CommonMenu::DrawLeftTitle(const Sprite& titleSprite,
                               glm::vec4 tint) const {
  if (MenuTransition.Progress > 0.34f) {
    Renderer->DrawSprite(titleSprite, LeftTitlePos, tint);
  }
}

void CommonMenu::UpdateTitles(glm::vec2 rightTitlepos, glm::vec2 leftTitlePos,
                              bool vertical) {
  if (MenuTransition.Progress <= 0.34f) return;

  RedTitleLabelPos = Profile::CHLCC::CommonMenu::Get().RedBarLabelPosition;
  RightTitlePos = rightTitlepos;
  LeftTitlePos = leftTitlePos;

  if (!TitleFade.IsIn()) {
    if (vertical) {
      const float delta = glm::mix(
          leftTitlePos.y, Profile::Game::Get().DesignHeight + leftTitlePos.y,
          1.01011f * std::sin(1.62223f * TitleFade.Progress + 3.152f) +
              1.01012f);
      LeftTitlePos.y += delta;
    } else {
      const float delta = glm::mix(
          Profile::Game::Get().DesignWidth, 0.0f,
          std::sin(TitleFade.Progress * std::numbers::pi_v<float> * 0.5f));
      LeftTitlePos.x += delta;
    }
  }

  if (MenuTransition.Progress >= 0.73f) return;

  const auto delta =
      glm::mix(Profile::CHLCC::CommonMenu::Get().DiagonalTitlesOffsetStart,
               Profile::CHLCC::CommonMenu::Get().DiagonalTitlesOffsetEnd,
               MenuTransition.Progress);
  // RedTitleLabelPos should not update when submenu is open from sys menu
  if (!GetFlag(SF_SYSTEMMENU)) {
    RedTitleLabelPos += delta;
  }
  RightTitlePos += delta;
}

void CommonMenu::DrawBackgroundFilter() {
  Renderer->CaptureScreencap(ShaderScreencapture.BgSprite);
  Renderer->DrawCHLCCMenuBackground(
      ShaderScreencapture.BgSprite,
      Profile::CHLCC::CommonMenu::Get().BackgroundFilter,
      RectF(0.0f, 0.0f, Profile::Game::Get().DesignWidth,
            Profile::Game::Get().DesignHeight),
      std::clamp(MenuTransition.Progress * 2.0f, 0.0f, 1.0f));
}

}  // namespace CHLCC
}  // namespace UI
}  // namespace Impacto