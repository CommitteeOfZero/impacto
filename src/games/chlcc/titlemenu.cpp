#include "titlemenu.h"

#include "../../spritesheet.h"

#include "../../renderer/renderer.h"
#include "../../mem.h"
#include "../../inputsystem.h"
#include "../../vm/interface/input.h"
#include "../../ui/widgets/label.h"
#include "../../profile/ui/titlemenu.h"
#include "../../profile/games/chlcc/titlemenu.h"
#include "../../profile/scriptvars.h"
#include "../../background2d.h"
#include "../../profile/game.h"
#include "../../profile/vm.h"
#include "../../profile/patch.h"
#include "../../data/achievementsystem.h"
#include <vector>

namespace Impacto {
namespace UI {
namespace CHLCC {

using namespace Impacto::Profile::ScriptVars;
using namespace Impacto::Profile;

using namespace Impacto::Vm::Interface;

using namespace Impacto::UI::Widgets::CHLCC;

enum class TitleDispCtState : uint8_t {
  IntroAnimation,
  PressStart,
  EmptyBackground,
  MainEntriesFading,
  MainEntriesControl,
  LoadSubEntriesFading,
  LoadSubEntriesControl,
  ExtraSubEntriesFading,
  ExtraSubEntriesControl,
  SystemSubEntriesFading,
  SystemSubEntriesControl,
};

static TitleDispCtState ResolveTitleDispCtState() {
  if (Profile::Vm::Get().GameInstructionSet ==
      Impacto::Vm::InstructionSet::LCCSwitch) {
    using namespace TitleMenuMode::Switch;
    switch (ScrWork[SW_TITLEMODE]) {
      case Mode::IntroAnimation:
        return TitleDispCtState::IntroAnimation;
      case Mode::PressStart:
        return TitleDispCtState::PressStart;
    }
  } else {
    using namespace TitleMenuMode::PS3;
    switch (static_cast<Mode>(ScrWork[SW_TITLEDISPCT])) {
      case Mode::IntroAnimation:
        return TitleDispCtState::IntroAnimation;
      case Mode::PressStart:
        return TitleDispCtState::PressStart;
      case Mode::EmptyBackground:
        return TitleDispCtState::EmptyBackground;
      case Mode::MainEntriesFading:
        return TitleDispCtState::MainEntriesFading;
      case Mode::MainEntriesControl:
        return TitleDispCtState::MainEntriesControl;
      case Mode::LoadSubEntriesFading:
        return TitleDispCtState::LoadSubEntriesFading;
      case Mode::LoadSubEntriesControl:
        return TitleDispCtState::LoadSubEntriesControl;
      case Mode::ExtraSubEntriesFading:
        return TitleDispCtState::ExtraSubEntriesFading;
      case Mode::ExtraSubEntriesControl:
        return TitleDispCtState::ExtraSubEntriesControl;
      case Mode::SystemSubEntriesFading:
        return TitleDispCtState::SystemSubEntriesFading;
      case Mode::SystemSubEntriesControl:
        return TitleDispCtState::SystemSubEntriesControl;
    }
  }
  ImpLog(LogLevel::Error, LogChannel::General, "Unknown title menu state: {}\n",
         Profile::Vm::Get().GameInstructionSet ==
                 Impacto::Vm::InstructionSet::LCCSwitch
             ? ScrWork[SW_TITLEMODE]
             : ScrWork[SW_TITLEDISPCT]);
  return TitleDispCtState::EmptyBackground;
}

void TitleMenu::MenuButtonOnClick(Widgets::Button* target) {
  target->Hovered = false;
  ScrWork[SW_TITLECUR1] = target->Id;
  ChoiceMade = true;
  // disable focus immediately, so MainItems couldn't get stuck being hovered
  MainItems->HasFocus = false;
}

void TitleMenu::SecondaryButtonOnClick(Widgets::Button* target) {
  ScrWork[SW_TITLECUR2] = target->Id;
  ChoiceMade = true;
}

void TitleMenu::ExitButtonOnClick(Widgets::Button* target) {
  PADinputButtonWentDown = PADinputButtonWentDown & ~PAD1A;
  PADinputMouseWentDown = PADinputMouseWentDown & ~PAD1A;
  Input::KeyboardButtonWentDown[SDL_SCANCODE_ESCAPE] = true;
}

TitleMenu::TitleMenu() {
  MainItems = new Widgets::Group(this);
  LoadItems = new Widgets::Group(this);
  LockedExtraItems = new Widgets::Group(this);
  UnlockedExtraItems = new Widgets::Group(this);
  SystemItems = new Widgets::Group(this);

  auto onClick = [this](auto* btn) { return MenuButtonOnClick(btn); };
  auto secondaryOnClick = [this](auto* btn) {
    return SecondaryButtonOnClick(btn);
  };

  // Start menu button
  const auto& titleMenu = Profile::CHLCC::TitleMenu::Get();
  const auto& titleMenuProfile = Profile::TitleMenu::Get();
  Start = new TitleButton(
      0, titleMenuProfile.MenuEntriesSprites[0],
      titleMenuProfile.MenuEntriesHSprites[0], titleMenu.ItemHighlightSprite,
      glm::vec2(titleMenu.ItemHighlightOffset.x - 1.0f,
                titleMenu.ItemYBase - 1.0f + 0 * titleMenu.ItemPadding));
  Start->OnClickHandler = onClick;
  MainItems->Add(Start, FDIR_DOWN);

  // Load menu button
  Load = new TitleButton(
      1, titleMenuProfile.MenuEntriesSprites[1],
      titleMenuProfile.MenuEntriesHSprites[1], titleMenu.ItemHighlightSprite,
      glm::vec2(titleMenu.ItemHighlightOffset.x - 1.0f,
                titleMenu.ItemYBase - 1.0f + 1 * titleMenu.ItemPadding));
  Load->OnClickHandler = onClick;
  MainItems->Add(Load, FDIR_DOWN);

  // Extra menu button
  Extra = new TitleButton(
      2, titleMenuProfile.MenuEntriesSprites[2],
      titleMenuProfile.MenuEntriesHSprites[2], titleMenu.ItemHighlightSprite,
      glm::vec2(titleMenu.ItemHighlightOffset.x - 1.0f,
                titleMenu.ItemYBase - 1.0f + 2 * titleMenu.ItemPadding));
  Extra->OnClickHandler = onClick;
  MainItems->Add(Extra, FDIR_DOWN);

  // System menu button
  System = new TitleButton(
      3, titleMenuProfile.MenuEntriesSprites[3],
      titleMenuProfile.MenuEntriesHSprites[3], titleMenu.ItemHighlightSprite,
      glm::vec2(titleMenu.ItemHighlightOffset.x - 1.0f,
                titleMenu.ItemYBase - 1.0f + 3 * titleMenu.ItemPadding));
  System->OnClickHandler = onClick;
  MainItems->Add(System, FDIR_DOWN);

  // Exit menu button (Configuration/Patch driven)
  if (Profile::Patch::Get().HasScriptedExitLogic) {
    auto* const exitPtr = new TitleButton(
        4, titleMenu.ExitSprite, titleMenu.ExitHighlightSprite,
        titleMenu.ItemHighlightSprite,
        glm::vec2(titleMenu.ItemHighlightOffset.x - 1.0f,
                  titleMenu.ItemYBase - 1.0f + 4 * titleMenu.ItemPadding));
    exitPtr->OnClickHandler = [this](auto* btn) {
      return ExitButtonOnClick(btn);
    };

    Exit.emplace(*exitPtr);
    MainItems->Add(exitPtr, FDIR_DOWN);
  }

  // Quick Load secondary Load menu button
  QuickLoad = new TitleButton(
      0, titleMenuProfile.MenuEntriesSprites[4],
      titleMenuProfile.MenuEntriesHSprites[4],
      titleMenu.SecondaryItemHighlightSprite,
      glm::vec2(titleMenu.SecondaryItemX, titleMenu.ItemLoadQuickY));
  QuickLoad->OnClickHandler = secondaryOnClick;
  QuickLoad->IsSubButton = true;
  QuickLoad->LineDecoration = titleMenu.LineSprites[2];
  QuickLoad->LineY = titleMenu.SecondaryMenuLoadLineY;
  LoadItems->Add(QuickLoad, FDIR_DOWN);

  // Sub Load secondary Load menu button
  SubLoad =
      new TitleButton(1, titleMenuProfile.MenuEntriesSprites[5],
                      titleMenuProfile.MenuEntriesHSprites[5],
                      titleMenu.SecondaryItemHighlightSprite,
                      glm::vec2(titleMenu.SecondaryItemX, titleMenu.ItemLoadY));
  SubLoad->OnClickHandler = secondaryOnClick;
  SubLoad->IsSubButton = true;
  SubLoad->LineDecoration = titleMenu.LineSprites[3];
  SubLoad->LineY = titleMenu.SecondaryMenuLoadQuickLineY;
  LoadItems->Add(SubLoad, FDIR_DOWN);

  // Locked Extra Menus

  // Clear List secondary Extra menu button
  ClearList = new TitleButton(
      0, titleMenuProfile.MenuEntriesSprites[6],
      titleMenuProfile.MenuEntriesHSprites[6],
      titleMenu.SecondaryItemHighlightSprite,
      glm::vec2(titleMenu.SecondaryItemX, titleMenu.ItemSoundLibraryY));
  ClearList->OnClickHandler = secondaryOnClick;
  ClearList->IsSubButton = true;
  ClearList->LineDecoration = titleMenu.LineSprites[2];
  ClearList->LineY = titleMenu.SecondaryMenuExtraSoundY;
  LockedExtraItems->Add(ClearList, FDIR_DOWN);

  // Tips secondary Extra menu button
  Tips = new TitleButton(
      1, titleMenuProfile.MenuEntriesSprites[10],
      titleMenuProfile.MenuEntriesHSprites[10],
      titleMenu.SecondaryItemHighlightSprite,
      glm::vec2(titleMenu.SecondaryItemX, titleMenu.ItemMovieLibraryY));
  Tips->OnClickHandler = secondaryOnClick;
  Tips->IsSubButton = true;
  Tips->LineDecoration = titleMenu.LineSprites[3];
  Tips->LineY = titleMenu.SecondaryMenuExtraMovieY;
  LockedExtraItems->Add(Tips, FDIR_DOWN);

  if (AchievementSystem::Implementation->GetAchievementCount() != 0) {
    // Trophy secondary Extra menu button
    Trophy = new TitleButton(
        2, titleMenuProfile.MenuEntriesSprites[11],
        titleMenuProfile.MenuEntriesHSprites[11],
        titleMenu.SecondaryItemHighlightSprite,
        glm::vec2(titleMenu.SecondaryItemX, titleMenu.ItemTipsY));
    Trophy->OnClickHandler = secondaryOnClick;
    Trophy->IsSubButton = true;
    Trophy->LineDecoration = titleMenu.LineSprites[4];
    Trophy->LineY = titleMenu.SecondaryMenuExtraTipsY;
    LockedExtraItems->Add(Trophy, FDIR_DOWN);
  }

  // Unlocked Extra Menus

  // Clear List secondary Extra menu button
  ClearList = new TitleButton(
      0, titleMenuProfile.MenuEntriesSprites[6],
      titleMenuProfile.MenuEntriesHSprites[6],
      titleMenu.SecondaryItemHighlightSprite,
      glm::vec2(titleMenu.SecondaryItemX, titleMenu.ItemClearListY));
  ClearList->OnClickHandler = secondaryOnClick;
  ClearList->IsSubButton = true;
  ClearList->LineDecoration = titleMenu.LineSprites[0];
  ClearList->LineY = titleMenu.SecondaryMenuExtraClearY;
  UnlockedExtraItems->Add(ClearList, FDIR_DOWN);

  // CG Library secondary Extra menu button
  CGLibrary = new TitleButton(
      1, titleMenuProfile.MenuEntriesSprites[7],
      titleMenuProfile.MenuEntriesHSprites[7],
      titleMenu.SecondaryItemHighlightSprite,
      glm::vec2(titleMenu.SecondaryItemX, titleMenu.ItemCGLibraryY));
  CGLibrary->OnClickHandler = secondaryOnClick;
  CGLibrary->IsSubButton = true;
  CGLibrary->LineDecoration = titleMenu.LineSprites[1];
  CGLibrary->LineY = titleMenu.SecondaryMenuExtraCGY;
  UnlockedExtraItems->Add(CGLibrary, FDIR_DOWN);

  // Sound Library secondary Extra menu button
  SoundLibrary = new TitleButton(
      2, titleMenuProfile.MenuEntriesSprites[8],
      titleMenuProfile.MenuEntriesHSprites[8],
      titleMenu.SecondaryItemHighlightSprite,
      glm::vec2(titleMenu.SecondaryItemX, titleMenu.ItemSoundLibraryY));
  SoundLibrary->OnClickHandler = secondaryOnClick;
  SoundLibrary->IsSubButton = true;
  SoundLibrary->LineDecoration = titleMenu.LineSprites[2];
  SoundLibrary->LineY = titleMenu.SecondaryMenuExtraSoundY;
  UnlockedExtraItems->Add(SoundLibrary, FDIR_DOWN);

  // Movie Library secondary Extra menu button
  MovieLibrary = new TitleButton(
      3, titleMenuProfile.MenuEntriesSprites[9],
      titleMenuProfile.MenuEntriesHSprites[9],
      titleMenu.SecondaryItemHighlightSprite,
      glm::vec2(titleMenu.SecondaryItemX, titleMenu.ItemMovieLibraryY));
  MovieLibrary->OnClickHandler = secondaryOnClick;
  MovieLibrary->IsSubButton = true;
  MovieLibrary->LineDecoration = titleMenu.LineSprites[3];
  MovieLibrary->LineY = titleMenu.SecondaryMenuExtraMovieY;
  UnlockedExtraItems->Add(MovieLibrary, FDIR_DOWN);

  // Tips secondary Extra menu button
  Tips =
      new TitleButton(4, titleMenuProfile.MenuEntriesSprites[10],
                      titleMenuProfile.MenuEntriesHSprites[10],
                      titleMenu.SecondaryItemHighlightSprite,
                      glm::vec2(titleMenu.SecondaryItemX, titleMenu.ItemTipsY));
  Tips->OnClickHandler = secondaryOnClick;
  Tips->IsSubButton = true;
  Tips->LineDecoration = titleMenu.LineSprites[4];
  Tips->LineY = titleMenu.SecondaryMenuExtraTipsY;
  UnlockedExtraItems->Add(Tips, FDIR_DOWN);

  if (AchievementSystem::Implementation->GetAchievementCount() != 0) {
    // Trophy secondary Extra menu button
    Trophy = new TitleButton(
        5, titleMenuProfile.MenuEntriesSprites[11],
        titleMenuProfile.MenuEntriesHSprites[11],
        titleMenu.SecondaryItemHighlightSprite,
        glm::vec2(titleMenu.SecondaryItemX, titleMenu.ItemTrophyY));
    Trophy->OnClickHandler = secondaryOnClick;
    Trophy->IsSubButton = true;
    Trophy->LineDecoration = titleMenu.LineSprites[5];
    Trophy->LineY = titleMenu.SecondaryMenuExtraTrophyY;
    UnlockedExtraItems->Add(Trophy, FDIR_DOWN);
  }

  // Option secondary System menu button
  Config = new TitleButton(
      0, titleMenuProfile.MenuEntriesSprites[12],
      titleMenuProfile.MenuEntriesHSprites[12],
      titleMenu.SecondaryItemHighlightSprite,
      glm::vec2(titleMenu.SecondaryItemX, titleMenu.ItemConfigY));
  Config->OnClickHandler = secondaryOnClick;
  Config->IsSubButton = true;
  Config->LineDecoration = titleMenu.LineSprites[2];
  Config->LineY = titleMenu.SecondaryMenuSystemConfigY;
  SystemItems->Add(Config, FDIR_DOWN);

  // System Save secondary System menu button
  SystemSave = new TitleButton(
      1, titleMenuProfile.MenuEntriesSprites[13],
      titleMenuProfile.MenuEntriesHSprites[13],
      titleMenu.SecondaryItemHighlightSprite,
      glm::vec2(titleMenu.SecondaryItemX, titleMenu.ItemSystemSaveY));
  SystemSave->OnClickHandler = secondaryOnClick;
  SystemSave->IsSubButton = true;
  SystemSave->LineDecoration = titleMenu.LineSprites[3];
  SystemSave->LineY = titleMenu.SecondaryMenuSystemSaveY;
  SystemItems->Add(SystemSave, FDIR_DOWN);

  CurrentExtraItems = LockedExtraItems;

  SpinningCircleAnimation.LoopMode = AnimationLoopMode::Loop;
  SpinningCircleAnimation.SetDuration(
      titleMenu.SpinningCircleAnimationDuration);
  SpinningCircleFlashingAnimation.LoopMode =
      AnimationLoopMode::ReverseDirection;
  SpinningCircleFlashingAnimation.SetDuration(
      titleMenu.SpinningCircleFlashingAnimationDuration);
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

void TitleMenu::Hide() {
  if (State != Hidden) {
    State = Hidden;
    if (LastFocusedMenu != 0) {
      UI::FocusedMenu = LastFocusedMenu;
      LastFocusedMenu->IsFocused = true;
    } else {
      UI::FocusedMenu = 0;
    }
    IsFocused = false;

    MainItems->Hide();
    LoadItems->Hide();
    SystemItems->Hide();
    UnlockedExtraItems->Hide();
  }
}

void TitleMenu::ResetIntroSequence() {
  IntroSequence.Reset();
  SpinningCircleAnimation.Reset();
  SpinningCircleFlashingAnimation.Reset();
}

void TitleMenu::Update(float dt) {
  const auto presentationState = ResolveTitleDispCtState();
  UpdateInput(dt);
  PressToStartAnimation.Update(dt);
  SpinningCircleAnimation.Update(dt);
  SpinningCircleFlashingAnimation.Update(dt);
  PrimaryFadeAnimation.Update(dt);
  SecondaryFadeAnimation.Update(dt);

  if (GetFlag(SF_TITLEMODE)) {
    Show();
  } else if (State == Shown &&
             presentationState != TitleDispCtState::ExtraSubEntriesControl) {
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
    MainItems->UpdateInput(dt);
    MainItems->Update(dt);
    const float secondarySmoothProgress =
        glm::smoothstep(0.0f, 1.0f, SecondaryFadeAnimation.Progress);
    LoadItems->Tint.a = secondarySmoothProgress;
    LoadItems->UpdateInput(dt);
    LoadItems->Update(dt);
    CurrentExtraItems->Tint.a = secondarySmoothProgress;
    CurrentExtraItems->UpdateInput(dt);
    CurrentExtraItems->Update(dt);
    SystemItems->Tint.a = secondarySmoothProgress;
    SystemItems->UpdateInput(dt);
    SystemItems->Update(dt);

    switch (presentationState) {
      case TitleDispCtState::IntroAnimation: {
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
      case TitleDispCtState::PressStart: {
        MainItems->MoveTo(
            {-Profile::CHLCC::TitleMenu::Get().ItemHighlightOffset.x, 0});
        if (!GetFlag(SF_TITLEMODE)) {
          Hide();
          break;
        }
        if (PressToStartAnimation.State == AnimationState::Stopped) {
          PressToStartAnimation.StartIn();
        }
      } break;
      case TitleDispCtState::EmptyBackground: {
        MainItems->MoveTo(
            {-Profile::CHLCC::TitleMenu::Get().ItemHighlightOffset.x, 0});
        PrimaryFadeAnimation.Reset(AnimationDirection::In);
        SecondaryFadeAnimation.Reset(AnimationDirection::In);
      } break;
      case TitleDispCtState::MainEntriesFading: {
        if (MainItems->VisibilityState == Hidden && ScrWork[SW_TITLECT] == 0) {
          MainItems->Show();
          MainItems->Tint.a = 0.0f;
          CurrentlyFocusedElement = Start;
          Start->HasFocus = true;
          PrimaryFadeAnimation.StartIn();
          const glm::vec2 mainItemsEndPos = {0, 0};
          MainItems->MoveTo(mainItemsEndPos, PrimaryFadeAnimation.DurationIn);
        } else if (MainItems->VisibilityState != Hidden &&
                   ScrWork[SW_TITLECT] == 32) {
          PrimaryFadeAnimation.StartOut();
          const glm::vec2 mainItemsEndPos = {
              -Profile::CHLCC::TitleMenu::Get().ItemHighlightOffset.x, 0};
          MainItems->MoveTo(mainItemsEndPos, PrimaryFadeAnimation.DurationOut);

        } else if (ScrWork[SW_TITLECT] == 0) {
          MainItems->Hide();
        }

      } break;
      case TitleDispCtState::MainEntriesControl: {
        MainItems->MoveTo({0, 0});
        if (!GetFlag(SF_TITLEMODE)) {
          Hide();
        }
      } break;
      case TitleDispCtState::LoadSubEntriesFading: {
        if (LoadItems->VisibilityState == Hidden && ScrWork[SW_TITLECT] == 0) {
          LoadItems->Show();
          LoadItems->Tint.a = 0.0f;
          MainItems->HasFocus = false;
          CurrentlyFocusedElement = QuickLoad;
          QuickLoad->HasFocus = true;
          SecondaryFadeAnimation.StartIn();

        } else if (LoadItems->VisibilityState != Hidden &&
                   ScrWork[SW_TITLECT] == 32) {
          SecondaryFadeAnimation.StartOut();

        } else if (ScrWork[SW_TITLECT] == 0) {
          LoadItems->Hide();
          MainItems->HasFocus = true;
        }
      } break;
      case TitleDispCtState::ExtraSubEntriesFading: {
        if (CurrentExtraItems->VisibilityState == Hidden &&
            ScrWork[SW_TITLECT] == 0) {
          CurrentExtraItems->Show();
          CurrentExtraItems->Tint.a = 0.0f;
          MainItems->HasFocus = false;
          CurrentlyFocusedElement = ClearList;
          ClearList->HasFocus = true;
          SecondaryFadeAnimation.StartIn();

        } else if (CurrentExtraItems->VisibilityState != Hidden &&
                   ScrWork[SW_TITLECT] == 32) {
          SecondaryFadeAnimation.StartOut();

        } else if (ScrWork[SW_TITLECT] == 0) {
          CurrentExtraItems->Hide();
          MainItems->HasFocus = true;
        }
      } break;
      case TitleDispCtState::SystemSubEntriesFading: {
        if (SystemItems->VisibilityState == Hidden &&
            ScrWork[SW_TITLECT] == 0) {
          SystemItems->Show();
          SystemItems->Tint.a = 0.0f;
          MainItems->HasFocus = false;
          CurrentlyFocusedElement = Config;
          Config->HasFocus = true;
          SecondaryFadeAnimation.StartIn();

        } else if (SystemItems->VisibilityState != Hidden &&
                   ScrWork[SW_TITLECT] == 32) {
          SecondaryFadeAnimation.StartOut();

        } else if (ScrWork[SW_TITLECT] == 0) {
          SystemItems->Hide();
          MainItems->HasFocus = true;
        }
      } break;
      default:
        break;
    }
  }
}

void TitleMenu::Render() {
  const auto presentationState = ResolveTitleDispCtState();
  if (State != Hidden && GetFlag(SF_TITLEMODE)) {
    if (ScrWork[SW_MENUCT] < 64) {
      switch (presentationState) {
        case TitleDispCtState::IntroAnimation: {
          if (IntroSequence.FallingStarsAnimation.IsIn()) {
            Renderer->DrawSprite(
                Profile::CHLCC::TitleMenu::Get().BackgroundSprite,
                glm::vec2(0.0f));
          }

          if (SpinningCircleAnimation.State == AnimationState::Playing) {
            DrawSpinningCircle(IntroSequence.SeiraAnimation.Progress);
          }

          IntroSequence.Render();
        } break;
        case TitleDispCtState::PressStart: {
          DrawTitleMenuBackGraphics();
          glm::vec4 col = glm::vec4(1.0f);
          col.a = glm::smoothstep(0.0f, 1.0f, PressToStartAnimation.Progress);
          Renderer->DrawSprite(Profile::TitleMenu::Get().PressToStartSprite,
                               Profile::TitleMenu::Get().PressToStartPos, col);
        } break;
        case TitleDispCtState::EmptyBackground: {
          DrawTitleMenuBackGraphics();
        } break;
        case TitleDispCtState::MainEntriesFading: {
          DrawTitleMenuBackGraphics();
          MainItems->Render();
        } break;
        case TitleDispCtState::MainEntriesControl: {
          DrawTitleMenuBackGraphics();
          MainItems->Render();
        } break;
        case TitleDispCtState::LoadSubEntriesFading:
        case TitleDispCtState::LoadSubEntriesControl: {
          DrawTitleMenuBackGraphics();
          LoadItems->Render();
          MainItems->Render();
        } break;
        case TitleDispCtState::ExtraSubEntriesFading:
          [[fallthrough]];
        case TitleDispCtState::ExtraSubEntriesControl: {
          DrawTitleMenuBackGraphics();
          CurrentExtraItems->Render();
          MainItems->Render();
        } break;
        case TitleDispCtState::SystemSubEntriesFading:
          [[fallthrough]];
        case TitleDispCtState::SystemSubEntriesControl: {
          DrawTitleMenuBackGraphics();
          SystemItems->Render();
          MainItems->Render();
        } break;
        default:
          break;
      }
    }

    int maskAlpha = ScrWork[SW_TITLEMASKALPHA];
    glm::vec4 col = ScrWorkGetColor(SW_TITLEMASKCOLOR);
    col.a = glm::min(maskAlpha / 255.0f, 1.0f);
    Renderer->DrawQuad(RectF{0.0f, 0.0f, Profile::Game::Get().DesignWidth,
                             Profile::Game::Get().DesignHeight},
                       col);
  }
}

void TitleMenu::DrawSpinningCircle(float alpha) const {
  const CornersQuad dest =
      Profile::CHLCC::TitleMenu::Get()
          .SpinningCircleSprite.ScaledBounds()
          .Scale({2.0f, 2.0f}, {0.0f, 0.0f})
          .RotateAroundCenter(-SpinningCircleAnimation.Progress * 2.0f *
                              std::numbers::pi_v<float>)
          .Translate(Profile::CHLCC::TitleMenu::Get().SpinningCirclePosition);

  glm::vec4 tint = {1.0f, 1.0f, 1.0f, alpha};
  float intensity = SpinningCircleFlashingAnimation.Progress;
  glm::vec3 colorShift(intensity);

  Renderer->DrawSprite(Profile::CHLCC::TitleMenu::Get().SpinningCircleSprite,
                       dest, tint, colorShift);
}

void TitleMenu::DrawTitleMenuBackGraphics() const {
  const auto& titleMenu = Profile::CHLCC::TitleMenu::Get();
  Renderer->DrawSprite(titleMenu.BackgroundSprite, glm::vec2(0.0f));
  DrawSpinningCircle(1.0f);
  Renderer->DrawSprite(
      titleMenu.DelusionADVUnderSprite,
      titleMenu.DelusionADVPosition - titleMenu.DelusionADVPopoutOffset);
  Renderer->DrawSprite(titleMenu.DelusionADVSprite,
                       titleMenu.DelusionADVPosition);
  Renderer->DrawSprite(titleMenu.SeiraUnderSprite,
                       titleMenu.SeiraUnderPosition);
  Renderer->DrawSprite(titleMenu.SeiraSprite, titleMenu.SeiraPosition);
  Renderer->DrawSprite(titleMenu.CHLogoSprite, titleMenu.CHLogoPosition);
  Renderer->DrawSprite(titleMenu.LCCLogoUnderSprite,
                       titleMenu.LCCLogoUnderPosition);
  Renderer->DrawSprite(titleMenu.CopyrightTextSprite,
                       titleMenu.CopyrightTextPosition);

  for (size_t i : Profile::CHLCC::TitleMenu::LCCLogoDrawOrder) {
    Renderer->DrawSprite(titleMenu.LCCLogoSprites[i],
                         titleMenu.LCCLogoPositions[i]);
  }

  Renderer->DrawSprite(titleMenu.StarLogoSprite, titleMenu.StarLogoPosition);
}

}  // namespace CHLCC
}  // namespace UI
}  // namespace Impacto
