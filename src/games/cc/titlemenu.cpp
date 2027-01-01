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

using namespace Impacto::Profile::CC::TitleMenu;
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
  NewGame = new TitleButton(
      0, titleMenu.MenuEntriesSprites[0], titleMenu.MenuEntriesHSprites[0],
      ItemHighlightSprite,
      glm::vec2(((ItemHighlightOffsetX)-1.0f) + ItemHighlightOffsetX,
                (ItemYBase + (0 * ItemPadding))));
  NewGame->OnClickHandler = onClick;
  MainItems->Add(NewGame, FDIR_DOWN);

  // Continue menu button
  Continue =
      new TitleButton(1, titleMenu.MenuEntriesSprites[1],
                      titleMenu.MenuEntriesHSprites[1], ItemHighlightSprite,
                      glm::vec2(((ItemHighlightOffsetX)) + ItemHighlightOffsetX,
                                (ItemYBase + (1 * ItemPadding))));
  Continue->OnClickHandler = continueOnClick;
  MainItems->Add(Continue, FDIR_DOWN);

  // Extra menu button
  Extra =
      new TitleButton(2, titleMenu.MenuEntriesSprites[2],
                      titleMenu.MenuEntriesHSprites[2], ItemHighlightSprite,
                      glm::vec2(((ItemHighlightOffsetX)) + ItemHighlightOffsetX,
                                (ItemYBase + (2 * ItemPadding))));
  Extra->OnClickHandler = extraOnClick;
  MainItems->Add(Extra, FDIR_DOWN);

  // Config menu button
  Config =
      new TitleButton(20, titleMenu.MenuEntriesSprites[3],
                      titleMenu.MenuEntriesHSprites[3], ItemHighlightSprite,
                      glm::vec2(((ItemHighlightOffsetX)) + ItemHighlightOffsetX,
                                (ItemYBase + (3 * ItemPadding))));
  Config->OnClickHandler = onClick;
  MainItems->Add(Config, FDIR_DOWN);

  // Help menu button
  Help =
      new TitleButton(40, titleMenu.MenuEntriesSprites[4],
                      titleMenu.MenuEntriesHSprites[4], ItemHighlightSprite,
                      glm::vec2(((ItemHighlightOffsetX)) + ItemHighlightOffsetX,
                                (ItemYBase + (4 * ItemPadding))));
  Help->OnClickHandler = onClick;
  MainItems->Add(Help, FDIR_DOWN);

  // Load secondary Continue menu button
  Load = new TitleButton(10, LoadSprite, LoadHighlightSprite, nullSprite,
                         glm::vec2(((SecondaryFirstItemHighlightOffsetX)) +
                                       SecondaryFirstItemHighlightOffsetX,
                                   (ItemYBase + (2 * ItemPadding))));
  Load->OnClickHandler = onClick;
  Load->IsSubButton = true;
  ContinueItems->Add(Load, FDIR_RIGHT);

  // QuickLoad secondary Continue menu button
  QuickLoad =
      new TitleButton(11, QuickLoadSprite, QuickLoadHighlightSprite, nullSprite,
                      glm::vec2(((SecondarySecondItemHighlightOffsetX)) +
                                    SecondarySecondItemHighlightOffsetX,
                                (ItemYBase + (2 * ItemPadding))));
  QuickLoad->OnClickHandler = onClick;
  QuickLoad->IsSubButton = true;
  ContinueItems->Add(QuickLoad, FDIR_RIGHT);

  // Tips secondary Extra menu button
  Tips = new TitleButton(30, TipsSprite, TipsHighlightSprite, nullSprite,
                         glm::vec2(((SecondaryFirstItemHighlightOffsetX)) +
                                       SecondaryFirstItemHighlightOffsetX,
                                   (ItemYBase + (3 * ItemPadding))));
  Tips->OnClickHandler = onClick;
  Tips->IsSubButton = true;
  ExtraItems->Add(Tips, FDIR_RIGHT);

  // Library secondary Extra menu button
  Library =
      new TitleButton(31, LibrarySprite, LibraryHighlightSprite, nullSprite,
                      glm::vec2(((SecondarySecondItemHighlightOffsetX)) +
                                    SecondarySecondItemHighlightOffsetX,
                                (ItemYBase + (3 * ItemPadding))));
  Library->OnClickHandler = onClick;
  Library->IsSubButton = true;
  ExtraItems->Add(Library, FDIR_RIGHT);

  // EndingList secondary Extra menu button
  EndingList = new TitleButton(
      32, EndingListSprite, EndingListHighlightSprite, nullSprite,
      glm::vec2(((SecondaryThirdItemHighlightOffsetX)) +
                    SecondaryThirdItemHighlightOffsetX,
                (ItemYBase + (3 * ItemPadding))));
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
        PressToStartAnimation.DurationIn = PressToStartAnimFastDurationIn;
        PressToStartAnimation.DurationOut = PressToStartAnimFastDurationOut;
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
    switch (ScrWork[SW_TITLEMODE]) {
      using enum TitleMenuMode::PS4::Mode;
      case PressToStart: {
        DrawMainBackground(true);
        DrawStartButton();
        Renderer->DrawSprite(OverlaySprite,
                             RectF(0.0f, 0.0f, Profile::Game::Get().DesignWidth,
                                   Profile::Game::Get().DesignHeight));
        DrawSmoke(SmokeOpacityNormal);
        Renderer->DrawQuad(RectF(0.0f, 0.0f, Profile::Game::Get().DesignWidth,
                                 Profile::Game::Get().DesignHeight),
                           glm::vec4(1.0f, 1.0f, 1.0f,
                                     1.0f - ScrWork[SW_TITLEDISPCT] / 60.0f));
      } break;
      case StartTransition: {
        DrawMainBackground(true);
        DrawStartButton();
        Renderer->DrawSprite(OverlaySprite,
                             RectF(0.0f, 0.0f, Profile::Game::Get().DesignWidth,
                                   Profile::Game::Get().DesignHeight));
        DrawSmoke(SmokeOpacityNormal);
      } break;
      case Main: {
        float backgroundBoundsY = BackgroundBoundsYNormal,
              fenceBoundsY = FenceBoundsYNormal;
        if (GetFlag(SF_CLR_TRUE_CC)) {
          backgroundBoundsY = BackgroundBoundsYTrue;
          fenceBoundsY = FenceBoundsYTrue;
        }
        BackgroundSprite.Bounds = RectF(
            BackgroundBoundsX -
                (BackgroundBoundsX * MoveLeftAnimation.Progress),
            backgroundBoundsY, BackgroundBoundsWidth, BackgroundBoundsHeight);
        FenceSprite.Bounds =
            RectF(FenceBoundsX - (FenceBoundsX * MoveLeftAnimation.Progress),
                  fenceBoundsY, FenceBoundsWidth, FenceBoundsHeight);
        Renderer->DrawSprite(BackgroundSprite,
                             glm::vec2(BackgroundX, BackgroundY));
        Renderer->DrawSprite(FenceSprite, glm::vec2(FenceX, FenceY));
        Renderer->DrawSprite(
            CopyrightSprite,
            glm::vec2(CopyrightX +
                          (CopyrightXMoveOffset * MoveLeftAnimation.Progress),
                      CopyrightY));
        Renderer->DrawSprite(OverlaySprite,
                             RectF(0.0f, 0.0f, Profile::Game::Get().DesignWidth,
                                   Profile::Game::Get().DesignHeight));
        Renderer->DrawSprite(MenuSprite, glm::vec2(MenuX, MenuY));
        if (!GetFlag(SF_CLR_TRUE_CC)) {
          DrawSmoke(SmokeOpacityNormal);
        }
        MainItems->Render();
        ContinueItems->Render();
        ExtraItems->Render();
      } break;
      case FadingOut: {
      } break;
      case InitialFade: {
        DrawMainBackground(ScrWork[SW_TITLEDISPCT] / 32.0f);
        Renderer->DrawSprite(OverlaySprite,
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
  Renderer->DrawSprite(BackgroundSprite, glm::vec2(BackgroundX, BackgroundY),
                       col);
  Renderer->DrawSprite(FenceSprite, glm::vec2(FenceX, FenceY), col);
  Renderer->DrawSprite(CopyrightSprite, glm::vec2(CopyrightX, CopyrightY), col);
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
  SmokeSprite.Bounds = RectF(
      SmokeBoundsWidth - (SmokeAnimationBoundsXMax * SmokeAnimation.Progress) +
          SmokeAnimationBoundsXOffset,
      SmokeBoundsY,
      SmokeBoundsWidth -
          (SmokeAnimationBoundsXMax * (1.0f - SmokeAnimation.Progress)),
      SmokeBoundsHeight);
  Renderer->DrawSprite(SmokeSprite, glm::vec2(SmokeX, SmokeY), col);
  SmokeSprite.Bounds = RectF(
      SmokeBoundsX, SmokeBoundsY,
      SmokeBoundsWidth - (SmokeAnimationBoundsXMax * SmokeAnimation.Progress),
      SmokeBoundsHeight);
  Renderer->DrawSprite(
      SmokeSprite,
      glm::vec2(SmokeBoundsWidth - (SmokeAnimationBoundsXMax *
                                    (1.0f - SmokeAnimation.Progress)),
                SmokeY),
      col);
}

}  // namespace CC
}  // namespace UI
}  // namespace Impacto