#include "titlemenu_switch.h"

#include "../../profile/ui/titlemenu.h"
#include "../../profile/games/chlcc/titlemenu.h"
#include "../../background2d.h"
#include "../../vm/interface/input.h"
#include "../../log.h"

using namespace Impacto::Profile::ScriptVars;
using namespace Impacto::Profile::TitleMenu;
using namespace Impacto::Profile::CHLCC::TitleMenu;
using namespace Impacto::UI::Widgets::CHLCC;
using namespace Impacto::UI::CHLCC::TitleMenuMode::Switch;
using namespace Impacto::Vm::Interface;

namespace Impacto {
namespace UI {
namespace CHLCC_Switch {

void TitleMenu::MenuButtonOnClick(Widgets::Button* target) {
  target->Hovered = false;
  ScrWork[SW_TITLECUR] = target->Id;
  SetFlag(SF_TITLEEND, true);
  ChoiceMade = true;
  AllowsScriptInput = true;
  //  disable focus immediately, so MainItems couldn't get stuck being hovered
  MainItems->HasFocus = false;
}

void TitleMenu::CostumeButtonOnClick(Widgets::Button* target) {
  ScrWork[SW_TITLECUR] = target->Id;
  SetFlag(SF_TITLEEND, true);
  AllowsScriptInput = true;
}

void TitleMenu::AddCostumesButton() {
  const ButtonClickHandler onClick = [this](auto* btn) {
    CostumeButtonOnClick(btn);
  };
  Costume = new TitleButton(
      *CostumeButtonId, MenuEntriesSprites[*CostumeButtonSpriteId],
      MenuEntriesHSprites[*CostumeButtonSpriteId], SecondaryItemHighlightSprite,
      glm::vec2(SecondaryItemX, ItemTipsY));
  Costume->OnClickHandler = onClick;
  Costume->IsSubButton = true;
  Costume->LineDecoration = LineSprites[4];
  Costume->LineY = SecondaryMenuExtraTipsY;

  LockedExtraItems->Add(Costume);

  Costume = new TitleButton(
      *CostumeButtonId, MenuEntriesSprites[*CostumeButtonSpriteId],
      MenuEntriesHSprites[*CostumeButtonSpriteId], SecondaryItemHighlightSprite,
      glm::vec2(SecondaryItemX, ItemTrophyY));
  Costume->OnClickHandler = onClick;
  Costume->IsSubButton = true;
  Costume->LineDecoration = LineSprites[5];
  Costume->LineY = SecondaryMenuExtraTrophyY;
  UnlockedExtraItems->Add(Costume);
}

TitleMenu::TitleMenu() : CHLCC::TitleMenu() {
  const ButtonClickHandler primaryOnClick = [this](auto* btn) {
    MenuButtonOnClick(btn);
  };

  // Help Button
  Help = new TitleButton(*HelpButtonId, MenuEntriesSprites[*HelpButtonSpriteId],
                         MenuEntriesHSprites[*HelpButtonSpriteId],
                         ItemHighlightSprite,
                         glm::vec2(ItemHighlightOffset.x - 1.0f,
                                   ItemYBase - 1.0f + 4 * ItemPadding));
  Help->OnClickHandler = primaryOnClick;
  MainItems->Add(Help, FDIR_DOWN);

  Load->OnClickHandler = [this](Widgets::Button* target) {
    ContinueButtonOnClick(target);
  };
  Extra->OnClickHandler = [this](Widgets::Button* target) {
    ExtraButtonOnClick(target);
  };
  CreateLoadItems(primaryOnClick);
  CreateLockedExtraItems(primaryOnClick);
  CreateUnlockedExtraItems(primaryOnClick);
  AddCostumesButton();
  CurrentExtraItems = LockedExtraItems;
  TryAddExitButton();
}

void TitleMenu::ContinueButtonOnClick(Widgets::Button* target) {
  target->Hovered = false;
  if (CurrentSubMenu == LoadItems) return;
  ShowSubMenu(LoadItems, QuickLoad);
}

void TitleMenu::ExtraButtonOnClick(Widgets::Button* target) {
  target->Hovered = false;
  CurrentExtraItems =
      GetFlag(SF_EXTRA_ENA) ? UnlockedExtraItems : LockedExtraItems;
  ClearList = static_cast<TitleButton*>(CurrentExtraItems->Children.front());
  if (CurrentSubMenu == CurrentExtraItems) return;
  ShowSubMenu(CurrentExtraItems, ClearList);
}

void TitleMenu::Hide() {
  CHLCC::TitleMenu::Hide();
  LockedExtraItems->Hide();
  CurrentSubMenu = nullptr;
  InputLocked = false;
  AllowsScriptInput = true;
}

void TitleMenu::UpdateInput(float dt) {
  if (State != Shown || !IsFocused || !GetFlag(SF_TITLEMODE) ||
      ScrWork[SW_TITLEMODE] != MainEntriesControl || InputLocked ||
      ChoiceMade || PrimaryFadeAnimation.IsPlaying() ||
      SecondaryFadeAnimation.IsPlaying() ||
      MainItems->MoveAnimation.IsPlaying() ||
      std::ranges::any_of(Impacto::Backgrounds2D,
                          [](const auto& pair) { return pair.second->Show; })) {
    return;
  }

  const bool subMenuCanReceiveInput =
      CurrentSubMenu && CurrentSubMenu->VisibilityState == Shown &&
      CurrentSubMenu->HasFocus;
  const bool mainMenuCanReceiveInput =
      !CurrentSubMenu && MainItems->VisibilityState == Shown;
  if (!subMenuCanReceiveInput && !mainMenuCanReceiveInput) {
    return;
  }

  Menu::UpdateInput(dt);

  if (InputLocked) return;

  if (CurrentSubMenu) {
    if (!CurrentSubMenu->HasFocus) return;
    CurrentSubMenu->UpdateInput(dt);
    if (SecondaryFadeAnimation.IsIn() &&
        ((PADinputButtonWentDown & PAD1B) || (PADinputMouseWentDown & PAD1B))) {
      InputLocked = true;
      CurrentSubMenu->HasFocus = false;
      SecondaryFadeAnimation.StartOut();
    }
  } else if (MainItems->HasFocus) {
    MainItems->UpdateInput(dt);
  }
}

void TitleMenu::Update(float dt) {
  const auto presentationState = static_cast<Mode>(ScrWork[SW_TITLEMODE]);

  UpdateInput(dt);
  PressToStartAnimation.Update(dt);
  SpinningCircleAnimation.Update(dt);
  SpinningCircleFlashingAnimation.Update(dt);
  PrimaryFadeAnimation.Update(dt);
  SecondaryFadeAnimation.Update(dt);

  // TODO: don't forget about loading and about Hide when starting videos from
  // movie
  if (GetFlag(SF_TITLEMODE)) {
    Show();
  } else if (State == Shown
             // && presentationState != ExtraSubEntriesControl
  ) {
    // when loading/starting a game from a submenu
    Hide();
  }

  // CHLCC has "congrats" screen that is rendered as a BG on top of the title
  // menu while it's still focused, and it's possible to hover extraSubItems
  const bool hasVisibleBGs =
      std::ranges::any_of(Impacto::Backgrounds2D,
                          [](const auto& pair) { return pair.second->Show; });
  if (State == Shown && IsFocused && !hasVisibleBGs) {
    MainItems->Tint.a =
        glm::smoothstep(0.0f, 1.0f, PrimaryFadeAnimation.Progress);
    MainItems->Update(dt);
    const float secondarySmoothProgress =
        glm::smoothstep(0.0f, 1.0f, SecondaryFadeAnimation.Progress);
    LoadItems->Tint.a = secondarySmoothProgress;
    LoadItems->Update(dt);
    CurrentExtraItems->Tint.a = secondarySmoothProgress;
    CurrentExtraItems->Update(dt);
    switch (presentationState) {
      case IntroAnimation: {
        if (IntroSequence.IntroAnimation.IsIn() && ScrWork[SW_TITLECT] == 0) {
          ResetIntroSequence();
        }
        if (!IntroSequence.IntroAnimation.IsPlaying()) {
          IntroSequence.IntroAnimation.StartIn();
        }

        // Skip the animation if requested
        if (ScrWork[SW_TITLECT] >= 934 &&
            IntroSequence.IntroAnimation.State == AnimationState::Playing) {
          IntroSequence.IntroAnimation.Finish();
        }

        if (!IntroSequence.SeiraAnimation.IsOut() &&
            SpinningCircleAnimation.State == AnimationState::Stopped) {
          SpinningCircleAnimation.StartIn();
          SpinningCircleFlashingAnimation.StartIn();
        }

        IntroSequence.Update(dt);

        MainItems->Hide();
        // When returning to title menu from loading a game we need to hide the
        // load sub-menu
        if (LoadItems->VisibilityState != Hidden) {
          SecondaryFadeAnimation.StartOut();
          MainItems->HasFocus = true;
          LoadItems->Hide();
        }
      } break;
      case PressStart: {
        StartedFade = false;
        MainItems->MoveTo({-ItemHighlightOffset.x, 0});
        if (!GetFlag(SF_TITLEMODE)) {
          Hide();
          break;
        }
        if (PressToStartAnimation.State == AnimationState::Stopped) {
          PressToStartAnimation.StartIn();
        }
      } break;
      case MainEntriesFading: {
        if (StartedFade) break;
        if (MainItems->VisibilityState == Hidden && ScrWork[SW_TITLECT] == 0) {
          MainItems->Show();
          MainItems->Tint.a = 0.0f;
          CurrentlyFocusedElement = Start;
          Start->HasFocus = true;
          PrimaryFadeAnimation.StartIn();
          const glm::vec2 mainItemsEndPos = {0, 0};
          MainItems->MoveTo(mainItemsEndPos, PrimaryFadeAnimation.DurationIn);
          // prevents start of fading out and the end of fading it
          StartedFade = true;
        } else if (MainItems->VisibilityState != Hidden &&
                   ScrWork[SW_TITLECT] == 32) {
          PrimaryFadeAnimation.StartOut();
          const glm::vec2 mainItemsEndPos = {-ItemHighlightOffset.x, 0};
          MainItems->MoveTo(mainItemsEndPos, PrimaryFadeAnimation.DurationOut);
        } else if (ScrWork[SW_TITLECT] == 0) {
          MainItems->Hide();
        }
      } break;
      case PreMainState: {
        StartedFade = false;
        break;
      }
      case MainEntriesControl: {
        MainMenuUpdate();
      } break;
      default: {
        ImpLog(LogLevel::Error, LogChannel::General,
               "Unknown title menu state: {}\n", presentationState);

        break;
      }
    }
  }
}

void TitleMenu::Render() {
  const auto presentationState = static_cast<Mode>(ScrWork[SW_TITLEMODE]);
  if (State != Hidden && GetFlag(SF_TITLEMODE)) {
    if (ScrWork[SW_MENUCT] < 64) {
      switch (presentationState) {
        case IntroAnimation: {
          if (IntroSequence.FallingStarsAnimation.IsIn()) {
            Renderer->DrawSprite(BackgroundSprite, glm::vec2(0.0f));
          }

          if (SpinningCircleAnimation.State == AnimationState::Playing) {
            DrawSpinningCircle(IntroSequence.SeiraAnimation.Progress);
          }

          IntroSequence.Render();
        } break;
        case PressStart: {
          DrawTitleMenuBackGraphics();
          glm::vec4 col = glm::vec4(1.0f);
          col.a = glm::smoothstep(0.0f, 1.0f, PressToStartAnimation.Progress);
          Renderer->DrawSprite(PressToStartSprite, PressToStartPos, col);
        } break;
        case MainEntriesFading: {
          DrawTitleMenuBackGraphics();
          MainItems->Render();
        } break;
        case PreMainState:
        case MainEntriesControl: {
          DrawTitleMenuBackGraphics();
          if (CurrentSubMenu) {
            CurrentSubMenu->Render();
            if (CurrentSubMenu == CurrentExtraItems) {
              RenderCostumeState();
            }
          }
          MainItems->Render();
        } break;
        default: {
          ImpLog(LogLevel::Error, LogChannel::General,
                 "Unknown title menu state: {}\n", presentationState);
        } break;
      }
    }

    int maskAlpha = ScrWork[SW_TITLEMASKALPHA];
    glm::vec4 col = ScrWorkGetColor(SW_TITLEMASKCOLOR);
    col.a = glm::min(maskAlpha / 255.0f, 1.0f);
    Renderer->DrawQuad(RectF{0.0f, 0.0f, Profile::Game::DesignWidth,
                             Profile::Game::DesignHeight},
                       col);
  }
}

void TitleMenu::Show() {
  if (State != Shown) {
    CurrentExtraItems =
        GetFlag(SF_EXTRA_ENA) ? UnlockedExtraItems : LockedExtraItems;
    ClearList = static_cast<TitleButton*>(CurrentExtraItems->Children[0]);
    State = Shown;
    if (UI::FocusedMenu != 0) {
      LastFocusedMenu = UI::FocusedMenu;
      LastFocusedMenu->IsFocused = false;
    }
    IsFocused = true;
    UI::FocusedMenu = this;
    if (PressToStartAnimation.State == AnimationState::Stopped) {
      PressToStartAnimation.StartIn();
    }

    if (SpinningCircleAnimation.State == AnimationState::Stopped) {
      SpinningCircleAnimation.StartIn();
      SpinningCircleFlashingAnimation.StartIn();
    }
  }
}

void TitleMenu::ShowSubMenu(Widgets::Group* subMenu, Widget* initialFocus) {
  CurrentSubMenu = subMenu;
  CurrentSubMenu->Show();
  CurrentSubMenu->Tint.a = 0.0f;
  MainItems->HasFocus = false;
  CurrentlyFocusedElement = initialFocus;
  initialFocus->HasFocus = true;
  AllowsScriptInput = false;
  InputLocked = true;
  SecondaryFadeAnimation.StartIn();
}

void TitleMenu::MainMenuUpdate() {
  MainItems->MoveTo({0, 0});
  if (!GetFlag(SF_TITLEMODE)) {
    Hide();
    return;
  }

  if (CurrentSubMenu) {
    MainItems->HasFocus = false;
    if (SecondaryFadeAnimation.IsIn()) {
      InputLocked = false;
      CurrentSubMenu->HasFocus = IsFocused;
    }

    if (InputLocked && SecondaryFadeAnimation.IsOut()) {
      HideCurrentSubMenu();
    }
  } else if (IsFocused) {
    MainItems->HasFocus = true;
  }
}

void TitleMenu::HideCurrentSubMenu() {
  Widget* mainMenuFocus = nullptr;
  CurrentSubMenu->Hide();
  if (CurrentSubMenu == LoadItems) {
    mainMenuFocus = Load;
  } else if (CurrentSubMenu == CurrentExtraItems) {
    mainMenuFocus = Extra;
  }

  CurrentSubMenu = nullptr;
  InputLocked = false;
  AllowsScriptInput = true;
  MainItems->HasFocus = IsFocused;
  if (mainMenuFocus) {
    CurrentlyFocusedElement = mainMenuFocus;
    mainMenuFocus->HasFocus = IsFocused;
  }
}

void TitleMenu::RenderCostumeState() {
  const auto tint = CurrentExtraItems->Tint;
  const auto stateSprite =
      GetFlag(SF_ANOTHER_COSTUME) ? AnotherCostumeSprite : NormalCostumeSprite;
  const auto costumeButton =
      static_cast<TitleButton*>(CurrentExtraItems->Children.back());
  const glm::vec2 pos =
      costumeButton->Bounds.GetPos() +
      glm::vec2({costumeButton->HighlightSprite.Bounds.Width, 0});
  Renderer->DrawSprite(stateSprite, pos, tint);
}

}  // namespace CHLCC_Switch
}  // namespace UI
}  // namespace Impacto
