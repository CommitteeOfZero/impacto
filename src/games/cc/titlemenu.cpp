#include "titlemenu.h"

#include "../../texture/texture.h"
#include "../../spritesheet.h"
#include "../../io/vfs.h"

#include "../../profile/ui/titlemenu.h"
#include "../../profile/games/cc/titlemenu.h"
#include "../../renderer/renderer.h"
#include "../../texture/texture.h"
#include "../../spritesheet.h"
#include "../../audio/audiosystem.h"
#include "../../audio/audiostream.h"
#include "../../audio/audiochannel.h"
#include "../../io/vfs.h"
#include "../../mem.h"
#include "../../profile/scriptvars.h"
#include "../../profile/game.h"
#include "../../background2d.h"
#include "../../inputsystem.h"
#include "../../ui/widgets/label.h"
#include "../../vm/interface/input.h"

namespace Impacto {
namespace UI {
namespace CC {

using namespace Impacto::Profile::ScriptVars;

using namespace Impacto::Vm::Interface;

using namespace Impacto::UI::Widgets::CC;

void TitleMenu::MenuButtonOnClick(Widgets::Button* target) {
  target->Hovered = false;
  ScrWork[SW_TITLECUR1] = target->Id;
  SetFlag(SF_TITLEEND, 1);
  AllowsScriptInput = true;
}

void TitleMenu::ContinueButtonOnClick(Widgets::Button* target) {
  target->Hovered = false;
  CurrentSubMenu = ContinueItems;
  AllowsScriptInput = false;
}

void TitleMenu::ExtraButtonOnClick(Widgets::Button* target) {
  target->Hovered = false;
  CurrentSubMenu = ExtraItems;
  AllowsScriptInput = false;
}

TitleMenu::TitleMenu() {
  MainItems = new Widgets::Group(this);
  ContinueItems = new Widgets::Group(this);
  ContinueItems->WrapFocus = false;
  ExtraItems = new Widgets::Group(this);
  ExtraItems->WrapFocus = false;

  auto onClick = [this](auto* btn) { return MenuButtonOnClick(btn); };
  auto continueOnClick = [this](auto* btn) {
    return ContinueButtonOnClick(btn);
  };
  auto extraOnClick = [this](auto* btn) { return ExtraButtonOnClick(btn); };

  Sprite nullSprite = Sprite();
  nullSprite.Bounds = RectF(0.0f, 0.0f, 0.0f, 0.0f);

  // NewGame menu button
  const auto& titleMenu = Profile::TitleMenu::Get();
  const auto& titleMenuProfile = Profile::CC::TitleMenu::Get();
  NewGame = new TitleButton(
      0, titleMenu.MenuEntriesSprites[0], titleMenu.MenuEntriesHSprites[0],
      titleMenuProfile.ItemHighlightSprite,
      glm::vec2(
          ((titleMenuProfile.ItemHighlightOffsetX) - 1.0f) +
              titleMenuProfile.ItemHighlightOffsetX,
          (titleMenuProfile.ItemYBase + (0 * titleMenuProfile.ItemPadding))));
  NewGame->OnClickHandler = onClick;
  MainItems->Add(NewGame, FDIR_DOWN);

  // Continue menu button
  Continue = new TitleButton(
      1, titleMenu.MenuEntriesSprites[1], titleMenu.MenuEntriesHSprites[1],
      titleMenuProfile.ItemHighlightSprite,
      glm::vec2(
          ((titleMenuProfile.ItemHighlightOffsetX)) +
              titleMenuProfile.ItemHighlightOffsetX,
          (titleMenuProfile.ItemYBase + (1 * titleMenuProfile.ItemPadding))));
  Continue->OnClickHandler = continueOnClick;
  MainItems->Add(Continue, FDIR_DOWN);

  // Extra menu button
  Extra = new TitleButton(
      2, titleMenu.MenuEntriesSprites[2], titleMenu.MenuEntriesHSprites[2],
      titleMenuProfile.ItemHighlightSprite,
      glm::vec2(
          ((titleMenuProfile.ItemHighlightOffsetX)) +
              titleMenuProfile.ItemHighlightOffsetX,
          (titleMenuProfile.ItemYBase + (2 * titleMenuProfile.ItemPadding))));
  Extra->OnClickHandler = extraOnClick;
  MainItems->Add(Extra, FDIR_DOWN);

  // Config menu button
  Config = new TitleButton(
      20, titleMenu.MenuEntriesSprites[3], titleMenu.MenuEntriesHSprites[3],
      titleMenuProfile.ItemHighlightSprite,
      glm::vec2(
          ((titleMenuProfile.ItemHighlightOffsetX)) +
              titleMenuProfile.ItemHighlightOffsetX,
          (titleMenuProfile.ItemYBase + (3 * titleMenuProfile.ItemPadding))));
  Config->OnClickHandler = onClick;
  MainItems->Add(Config, FDIR_DOWN);

  // Help menu button
  Help = new TitleButton(
      40, titleMenu.MenuEntriesSprites[4], titleMenu.MenuEntriesHSprites[4],
      titleMenuProfile.ItemHighlightSprite,
      glm::vec2(
          ((titleMenuProfile.ItemHighlightOffsetX)) +
              titleMenuProfile.ItemHighlightOffsetX,
          (titleMenuProfile.ItemYBase + (4 * titleMenuProfile.ItemPadding))));
  Help->OnClickHandler = onClick;
  MainItems->Add(Help, FDIR_DOWN);

  // Load secondary Continue menu button
  Load = new TitleButton(
      10, titleMenuProfile.LoadSprite, titleMenuProfile.LoadHighlightSprite,
      nullSprite,
      glm::vec2(
          ((titleMenuProfile.SecondaryFirstItemHighlightOffsetX)) +
              titleMenuProfile.SecondaryFirstItemHighlightOffsetX,
          (titleMenuProfile.ItemYBase + (2 * titleMenuProfile.ItemPadding))));
  Load->OnClickHandler = onClick;
  Load->IsSubButton = true;
  ContinueItems->Add(Load, FDIR_RIGHT);

  // QuickLoad secondary Continue menu button
  QuickLoad = new TitleButton(
      11, titleMenuProfile.QuickLoadSprite,
      titleMenuProfile.QuickLoadHighlightSprite, nullSprite,
      glm::vec2(
          ((titleMenuProfile.SecondarySecondItemHighlightOffsetX)) +
              titleMenuProfile.SecondarySecondItemHighlightOffsetX,
          (titleMenuProfile.ItemYBase + (2 * titleMenuProfile.ItemPadding))));
  QuickLoad->OnClickHandler = onClick;
  QuickLoad->IsSubButton = true;
  ContinueItems->Add(QuickLoad, FDIR_RIGHT);

  // Tips secondary Extra menu button
  Tips = new TitleButton(
      30, titleMenuProfile.TipsSprite, titleMenuProfile.TipsHighlightSprite,
      nullSprite,
      glm::vec2(
          ((titleMenuProfile.SecondaryFirstItemHighlightOffsetX)) +
              titleMenuProfile.SecondaryFirstItemHighlightOffsetX,
          (titleMenuProfile.ItemYBase + (3 * titleMenuProfile.ItemPadding))));
  Tips->OnClickHandler = onClick;
  Tips->IsSubButton = true;
  ExtraItems->Add(Tips, FDIR_RIGHT);

  // Library secondary Extra menu button
  Library = new TitleButton(
      31, titleMenuProfile.LibrarySprite,
      titleMenuProfile.LibraryHighlightSprite, nullSprite,
      glm::vec2(
          ((titleMenuProfile.SecondarySecondItemHighlightOffsetX)) +
              titleMenuProfile.SecondarySecondItemHighlightOffsetX,
          (titleMenuProfile.ItemYBase + (3 * titleMenuProfile.ItemPadding))));
  Library->OnClickHandler = onClick;
  Library->IsSubButton = true;
  ExtraItems->Add(Library, FDIR_RIGHT);

  // EndingList secondary Extra menu button
  EndingList = new TitleButton(
      32, titleMenuProfile.EndingListSprite,
      titleMenuProfile.EndingListHighlightSprite, nullSprite,
      glm::vec2(
          ((titleMenuProfile.SecondaryThirdItemHighlightOffsetX)) +
              titleMenuProfile.SecondaryThirdItemHighlightOffsetX,
          (titleMenuProfile.ItemYBase + (3 * titleMenuProfile.ItemPadding))));
  EndingList->OnClickHandler = onClick;
  EndingList->IsSubButton = true;
  ExtraItems->Add(EndingList, FDIR_RIGHT);
}

void TitleMenu::Show() {
  if (State != Shown) {
    State = Shown;
    if (UI::FocusedMenu != 0) {
      LastFocusedMenu = UI::FocusedMenu;
      LastFocusedMenu->IsFocused = false;
    }
    IsFocused = true;
    UI::FocusedMenu = this;
    AllowsScriptInput = true;
    if (PressToStartAnimation.State == AnimationState::Stopped) {
      PressToStartAnimation.StartIn();
      SmokeAnimation.StartIn();
    }
  }
}
void TitleMenu::Hide() {
  if (State != Hidden) {
    State = Hidden;
    MainItems->Hide();
    if (LastFocusedMenu != 0) {
      UI::FocusedMenu = LastFocusedMenu;
      LastFocusedMenu->IsFocused = true;
    } else {
      UI::FocusedMenu = 0;
    }
    IsFocused = false;
    AllowsScriptInput = true;
  }
}

void TitleMenu::UpdateInput(float dt) {
  Menu::UpdateInput(dt);
  MainItems->UpdateInput(dt);
  if (CurrentSubMenu) {
    CurrentSubMenu->UpdateInput(dt);
    if ((PADinputButtonWentDown & PAD1B || PADinputMouseWentDown & PAD1B) &&
        CurrentSubMenu->VisibilityState != Hidden) {
      if (CurrentSubMenu == ContinueItems) {
        // HideContinueItems();
      }
      if (CurrentSubMenu == ExtraItems) {
        // HideExtraItems();
      }
      AllowsScriptInput = true;
    }
  }
}

void TitleMenu::Update(float dt) {
  UpdateInput(dt);

  PressToStartAnimation.Update(dt);
  SmokeAnimation.Update(dt);
  MoveLeftAnimation.Update(dt);
  if (GetFlag(SF_TITLEMODE)) {
    Show();
  } else {
    Hide();
  }

  if (State != Hidden && GetFlag(SF_TITLEMODE)) {
    switch (ScrWork[SW_TITLEMODE]) {
      using enum TitleMenuMode::PS4::Mode;
      case PressToStart: {
        PressToStartAnimation.DurationIn =
            Profile::TitleMenu::Get().PressToStartAnimDurationIn;
        PressToStartAnimation.DurationOut =
            Profile::TitleMenu::Get().PressToStartAnimDurationOut;
      } break;
      case StartTransition: {
        PressToStartAnimation.DurationIn =
            Profile::CC::TitleMenu::Get().PressToStartAnimFastDurationIn;
        PressToStartAnimation.DurationOut =
            Profile::CC::TitleMenu::Get().PressToStartAnimFastDurationOut;
      } break;
      case Main: {
        MainItems->Update(dt);
        ContinueItems->Update(dt);
        ExtraItems->Update(dt);
        if (MoveLeftAnimation.IsOut() && ScrWork[SW_TITLEDISPCT] > 0) {
          MoveLeftAnimation.StartIn();
        } else if (MoveLeftAnimation.IsIn() && ScrWork[SW_TITLEDISPCT] < 90) {
          MoveLeftAnimation.StartOut();
        }
        if (MainItems->VisibilityState == Hidden) {
          MainItems->Show();
          CurrentlyFocusedElement = NewGame;
          NewGame->HasFocus = true;
        }
      } break;
    }
  }
}

void TitleMenu::Render() {
  if (State != Hidden && GetFlag(SF_TITLEMODE)) {
    const auto& titleMenu = Profile::CC::TitleMenu::Get();
    switch (ScrWork[SW_TITLEMODE]) {
      using enum TitleMenuMode::PS4::Mode;
      case PressToStart: {
        DrawMainBackground(true);
        DrawStartButton();
        Renderer->DrawSprite(titleMenu.OverlaySprite,
                             RectF(0.0f, 0.0f, Profile::Game::Get().DesignWidth,
                                   Profile::Game::Get().DesignHeight));
        DrawSmoke(titleMenu.SmokeOpacityNormal);
        Renderer->DrawQuad(RectF(0.0f, 0.0f, Profile::Game::Get().DesignWidth,
                                 Profile::Game::Get().DesignHeight),
                           glm::vec4(1.0f, 1.0f, 1.0f,
                                     1.0f - ScrWork[SW_TITLEDISPCT] / 60.0f));
      } break;
      case StartTransition: {
        DrawMainBackground(true);
        DrawStartButton();
        Renderer->DrawSprite(titleMenu.OverlaySprite,
                             RectF(0.0f, 0.0f, Profile::Game::Get().DesignWidth,
                                   Profile::Game::Get().DesignHeight));
        DrawSmoke(titleMenu.SmokeOpacityNormal);
      } break;
      case Main: {
        float backgroundBoundsY = titleMenu.BackgroundBoundsYNormal,
              fenceBoundsY = titleMenu.FenceBoundsYNormal;
        if (GetFlag(SF_CLR_TRUE_CC)) {
          backgroundBoundsY = titleMenu.BackgroundBoundsYTrue;
          fenceBoundsY = titleMenu.FenceBoundsYTrue;
        }
        Sprite backgroundSprite = titleMenu.BackgroundSprite;
        backgroundSprite.Bounds = RectF(
            titleMenu.BackgroundBoundsX -
                (titleMenu.BackgroundBoundsX * MoveLeftAnimation.Progress),
            backgroundBoundsY, titleMenu.BackgroundBoundsWidth,
            titleMenu.BackgroundBoundsHeight);
        Sprite fenceSprite = titleMenu.FenceSprite;
        fenceSprite.Bounds =
            RectF(titleMenu.FenceBoundsX -
                      (titleMenu.FenceBoundsX * MoveLeftAnimation.Progress),
                  fenceBoundsY, titleMenu.FenceBoundsWidth,
                  titleMenu.FenceBoundsHeight);
        Renderer->DrawSprite(
            backgroundSprite,
            glm::vec2(titleMenu.BackgroundX, titleMenu.BackgroundY));
        Renderer->DrawSprite(fenceSprite,
                             glm::vec2(titleMenu.FenceX, titleMenu.FenceY));
        Renderer->DrawSprite(
            titleMenu.CopyrightSprite,
            glm::vec2(titleMenu.CopyrightX + (titleMenu.CopyrightXMoveOffset *
                                              MoveLeftAnimation.Progress),
                      titleMenu.CopyrightY));
        Renderer->DrawSprite(titleMenu.OverlaySprite,
                             RectF(0.0f, 0.0f, Profile::Game::Get().DesignWidth,
                                   Profile::Game::Get().DesignHeight));
        Renderer->DrawSprite(titleMenu.MenuSprite,
                             glm::vec2(titleMenu.MenuX, titleMenu.MenuY));
        if (!GetFlag(SF_CLR_TRUE_CC)) {
          DrawSmoke(titleMenu.SmokeOpacityNormal);
        }
        MainItems->Render();
        ContinueItems->Render();
        ExtraItems->Render();
      } break;
      case FadingOut: {
      } break;
      case InitialFade: {
        DrawMainBackground(ScrWork[SW_TITLEDISPCT] / 32.0f);
        Renderer->DrawSprite(titleMenu.OverlaySprite,
                             RectF(0.0f, 0.0f, Profile::Game::Get().DesignWidth,
                                   Profile::Game::Get().DesignHeight));
        DrawSmoke(ScrWork[SW_TITLEDISPCT] / 128.0f);
      } break;
    }
  }
}

void TitleMenu::DrawMainBackground(float opacity) {
  glm::vec4 col = glm::vec4(1.0f);
  col.a = opacity;
  const auto& titleMenu = Profile::CC::TitleMenu::Get();
  Renderer->DrawSprite(titleMenu.BackgroundSprite,
                       glm::vec2(titleMenu.BackgroundX, titleMenu.BackgroundY),
                       col);
  Renderer->DrawSprite(titleMenu.FenceSprite,
                       glm::vec2(titleMenu.FenceX, titleMenu.FenceY), col);
  Renderer->DrawSprite(titleMenu.CopyrightSprite,
                       glm::vec2(titleMenu.CopyrightX, titleMenu.CopyrightY),
                       col);
}

void TitleMenu::DrawStartButton() {
  glm::vec4 col = glm::vec4(1.0f);
  col.a = glm::smoothstep(0.0f, 1.0f, PressToStartAnimation.Progress);
  Renderer->DrawSprite(Profile::TitleMenu::Get().PressToStartSprite,
                       Profile::TitleMenu::Get().PressToStartPos, col);
}

void TitleMenu::DrawSmoke(float opacity) {
  glm::vec4 col = glm::vec4(1.0f);
  col.a = opacity;
  const auto& titleMenu = Profile::CC::TitleMenu::Get();
  Sprite smokeSprite = titleMenu.SmokeSprite;
  smokeSprite.Bounds =
      RectF(titleMenu.SmokeBoundsWidth -
                (titleMenu.SmokeAnimationBoundsXMax * SmokeAnimation.Progress) +
                titleMenu.SmokeAnimationBoundsXOffset,
            titleMenu.SmokeBoundsY,
            titleMenu.SmokeBoundsWidth - (titleMenu.SmokeAnimationBoundsXMax *
                                          (1.0f - SmokeAnimation.Progress)),
            titleMenu.SmokeBoundsHeight);
  Renderer->DrawSprite(smokeSprite,
                       glm::vec2(titleMenu.SmokeX, titleMenu.SmokeY), col);
  smokeSprite.Bounds =
      RectF(titleMenu.SmokeBoundsX, titleMenu.SmokeBoundsY,
            titleMenu.SmokeBoundsWidth -
                (titleMenu.SmokeAnimationBoundsXMax * SmokeAnimation.Progress),
            titleMenu.SmokeBoundsHeight);
  Renderer->DrawSprite(smokeSprite,
                       glm::vec2(titleMenu.SmokeBoundsWidth -
                                     (titleMenu.SmokeAnimationBoundsXMax *
                                      (1.0f - SmokeAnimation.Progress)),
                                 titleMenu.SmokeY),
                       col);
}

}  // namespace CC
}  // namespace UI
}  // namespace Impacto