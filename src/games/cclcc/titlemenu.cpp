#include "titlemenu.h"

#include "commonmenu.h"
#include "../cc/titlemenu.h"
#include "../../spritesheet.h"
#include "../../renderer/renderer.h"
#include "../../mem.h"
#include "../../inputsystem.h"
#include "../../ui/widgets/label.h"
#include "../../profile/ui/titlemenu.h"
#include "../../profile/games/cclcc/titlemenu.h"
#include "../../profile/games/cclcc/systemmenu.h"
#include "../../profile/scriptvars.h"
#include "../../profile/game.h"
#include "../../profile/patch.h"
#include "../../profile/vm.h"
#include "../../vm/interface/input.h"
#include "../../vm/vm.h"
#include "../../audio/audiosystem.h"
#include "../../profile/scriptinput.h"

namespace Impacto {
namespace UI {
namespace CCLCC {

using namespace Impacto::Profile::ScriptVars;
using namespace Impacto::Profile;

using namespace Impacto::Vm::Interface;

using namespace Impacto::UI::Widgets::CCLCC;

// game version agnostic
enum TitleMenuState : uint8_t {
  Invisible,
  PressToStart,
  StartTransition,
  Main,
  FadingOut,
  SubMenu,
  InitialFade,
  ClearList,
  FadingIn
};

static TitleMenuState LookupTitleMenuState(int scriptState) {
  ImpLogSlow(LogLevel::Trace, LogChannel::General, "title menu state: {}\n",
             scriptState);
  if (Profile::Vm::Get().GameInstructionSet ==
      Impacto::Vm::InstructionSet::LCCSwitch) {
    using namespace UI::CC::TitleMenuMode::Switch;
    switch (scriptState) {
      case Mode::Invisible:
        return Invisible;
      case Mode::PressToStart:
        return PressToStart;
      case Mode::StartTransition:
        return StartTransition;
      case 9:
      case Mode::Main:
        return Main;
      case Mode::FadingOut:
        return FadingOut;
      case Mode::SubMenu:
        return SubMenu;
      case Mode::InitialFade:
        return InitialFade;
      case Mode::ClearList:
        return ClearList;
      case Mode::FadingIn:
        return FadingIn;
    }
  } else {
    switch (scriptState) {
      using namespace UI::CC::TitleMenuMode::PS4;
      case Mode::Invisible:
        return Invisible;
      case Mode::PressToStart:
        return PressToStart;
      case Mode::StartTransition:
        return StartTransition;
      case Mode::Main:
        return Main;
      case Mode::FadingOut:
        return FadingOut;
      case Mode::SubMenu:
        return SubMenu;
      case Mode::InitialFade:
        return InitialFade;
      case Mode::ClearList:
        return ClearList;
    }
  }
  ImpLog(LogLevel::Error, LogChannel::General, "Unknown title menu state: {}\n",
         scriptState);
  return InitialFade;
}

void TitleMenu::MenuButtonOnClick(Widgets::Button* target) {
  TitleButton* button = static_cast<TitleButton*>(target);
  Audio::PlayInGroup(Audio::ACG_SE, "sysse", 2, false, 0);
  button->ChoiceBlinkAnimation.StartIn();
  AllowsScriptInput = false;
  InputLocked = true;
}

void TitleMenu::ContinueButtonOnClick(Widgets::Button* target) {
  target->Hovered = false;
  if (CurrentSubMenu == ContinueItems) return;
  Audio::PlayInGroup(Audio::ACG_SE, "sysse", 2, false, 0);
  CurrentSubMenu = ContinueItems;
  CurrentSubMenu->HasFocus = true;
  AllowsScriptInput = false;
  InputLocked = true;
  ShowContinueItems();
}

void TitleMenu::ExtraButtonOnClick(Widgets::Button* target) {
  target->Hovered = false;
  if (CurrentSubMenu == ExtraItems) return;
  // SetFlag(SF_CLR_FLAG, true); // Uncomment for testing
  if (!GetFlag(SF_CLR_FLAG)) {
    Audio::PlayInGroup(Audio::ACG_SE, "sysse", 4, false, 0);
    return;
  } else {
    Audio::PlayInGroup(Audio::ACG_SE, "sysse", 2, false, 0);
  }
  CurrentSubMenu = ExtraItems;
  CurrentSubMenu->HasFocus = true;
  AllowsScriptInput = false;
  InputLocked = true;
  ShowExtraItems();
}

void TitleMenu::ExitButtonOnClick(Widgets::Button* target) {
  target->Hovered = false;
  Audio::PlayInGroup(Audio::ACG_SE, "sysse", 2, false, 0);
  AllowsScriptInput = false;
  InputLocked = true;
  Input::KeyboardButtonWentDown[SDL_SCANCODE_ESCAPE] = true;
}

TitleMenu::TitleMenu() {
  const auto& titleMenuProfile = Profile::TitleMenu::Get();
  PressToStartAnimation.DurationIn =
      titleMenuProfile.PressToStartAnimDurationIn;
  PressToStartAnimation.DurationOut =
      titleMenuProfile.PressToStartAnimDurationOut;
  PressToStartAnimation.LoopMode = AnimationLoopMode::ReverseDirection;

  const auto& titleMenu = Profile::CCLCC::TitleMenu::Get();
  PrimaryFadeAnimation.DurationIn = titleMenu.PrimaryFadeInDuration;
  PrimaryFadeAnimation.DurationOut = titleMenu.PrimaryFadeOutDuration;
  SecondaryFadeAnimation.DurationIn = titleMenu.SecondaryFadeInDuration;
  SecondaryFadeAnimation.DurationOut = titleMenu.SecondaryFadeOutDuration;

  TitleAnimation.DurationIn = titleMenu.TitleAnimationDurationIn;
  TitleAnimation.DurationOut = titleMenu.TitleAnimationDurationOut;

  TitleAnimationSprite.MountPoint = "system";
  TitleAnimationSprite.LoadAsync(titleMenu.TitleAnimationFileId);

  MainItems = new Widgets::Group(this);
  ContinueItems = new Widgets::Group(this);
  ContinueItems->WrapFocus = false;
  ExtraItems = new Widgets::Group(this);
  ExtraItems->WrapFocus = false;

  Sprite nullSprite = Sprite();
  nullSprite.Bounds = RectF(0.0f, 0.0f, 0.0f, 0.0f);

  MenuLabel = new Widgets::Label(titleMenu.MenuSprite, titleMenu.MenuPos);

  auto onClick = [this](Widgets::Button* target) {
    return MenuButtonOnClick(target);
  };

  auto btnOnAnimComplete = [this](Widgets::Button* target) {
    TitleButton* button = static_cast<TitleButton*>(target);
    button->ChoiceBlinkAnimation.StartOut();
    ScrWork[SW_TITLECUR1] = target->Id;
    SetFlag(SF_TITLEEND, true);
    AllowsScriptInput = true;
    PADinputButtonWentDown &= ~PADcustom[6];
    IsFocused = false;
  };

  auto setupBtn = [&](TitleButton* btn, auto onClickHandler,
                      Widgets::Group* parent, Impacto::UI::FocusDirection dir) {
    btn->OnClickHandler = onClickHandler;
    btn->OnClickAnimCompleteHandler = btnOnAnimComplete;
    btn->IsSubButton = parent != MainItems;
    parent->Add(btn, dir);
  };

  // NewGame menu button
  NewGame = new TitleButton(
      titleMenu.NewButtonId, titleMenuProfile.MenuEntriesSprites[0],
      titleMenuProfile.MenuEntriesHSprites[0], titleMenu.ItemHighlightSprite,
      glm::vec2((-1.0f) + titleMenu.ItemHighlightOffset.x,
                (titleMenu.ItemYBase + (0 * titleMenu.ItemPadding))));
  setupBtn(NewGame, onClick, MainItems, FDIR_DOWN);

  // Continue menu button
  Continue = new TitleButton(
      1, titleMenuProfile.MenuEntriesSprites[1],
      titleMenuProfile.MenuEntriesHSprites[1], titleMenu.ItemHighlightSprite,
      glm::vec2(titleMenu.ItemHighlightOffset.x,
                (titleMenu.ItemYBase + (1 * titleMenu.ItemPadding))));
  setupBtn(
      Continue,
      [this](Widgets::Button* target) { return ContinueButtonOnClick(target); },
      MainItems, FDIR_DOWN);

  // Extra menu button
  Extra = new TitleButton(
      2, titleMenuProfile.MenuEntriesSprites[2],
      titleMenuProfile.MenuEntriesHSprites[2], titleMenu.ItemHighlightSprite,
      glm::vec2(titleMenu.ItemHighlightOffset.x,
                (titleMenu.ItemYBase + (2 * titleMenu.ItemPadding))));
  setupBtn(
      Extra,
      [this](Widgets::Button* target) { return ExtraButtonOnClick(target); },
      MainItems, FDIR_DOWN);

  // Config menu button
  Config = new TitleButton(
      titleMenu.ConfigButtonId, titleMenuProfile.MenuEntriesSprites[3],
      titleMenuProfile.MenuEntriesHSprites[3], titleMenu.ItemHighlightSprite,
      glm::vec2(titleMenu.ItemHighlightOffset.x,
                (titleMenu.ItemYBase + (3 * titleMenu.ItemPadding))));
  setupBtn(Config, onClick, MainItems, FDIR_DOWN);

  // Help menu button
  Help = new TitleButton(
      titleMenu.HelpButtonId, titleMenuProfile.MenuEntriesSprites[4],
      titleMenuProfile.MenuEntriesHSprites[4], titleMenu.ItemHighlightSprite,
      glm::vec2(titleMenu.ItemHighlightOffset.x,
                (titleMenu.ItemYBase + (4 * titleMenu.ItemPadding))));
  setupBtn(Help, onClick, MainItems, FDIR_DOWN);

  if (Profile::Patch::Get().HasScriptedExitLogic) {
    // Exit menu button (Configuration/Patch driven)
    auto* const exitPtr = new TitleButton(
        5, titleMenu.ExitSprite, titleMenu.ExitSprite,
        titleMenu.ItemHighlightSprite,
        glm::vec2(titleMenu.ItemHighlightOffset.x,
                  (titleMenu.ItemYBase + (5 * titleMenu.ItemPadding))));
    Exit.emplace(*exitPtr);
    setupBtn(
        exitPtr,
        [this](Widgets::Button* target) { return ExitButtonOnClick(target); },
        MainItems, FDIR_DOWN);
  }

  // Load secondary Continue menu button
  Load = new TitleButton(
      titleMenu.LoadButtonId, titleMenu.LoadSprite,
      titleMenu.LoadHighlightSprite, nullSprite,
      glm::vec2(titleMenu.SecondaryFirstItemHighlightOffsetX,
                (titleMenu.ItemYBase + (2 * titleMenu.ItemPadding))));
  setupBtn(Load, onClick, ContinueItems, FDIR_RIGHT);

  // QuickLoad secondary Continue menu button
  QuickLoad = new TitleButton(
      titleMenu.QLoadButtonId, titleMenu.QuickLoadSprite,
      titleMenu.QuickLoadHighlightSprite, nullSprite,
      glm::vec2(titleMenu.SecondarySecondItemHighlightOffsetX,
                (titleMenu.ItemYBase + (2 * titleMenu.ItemPadding))));
  setupBtn(QuickLoad, onClick, ContinueItems, FDIR_RIGHT);

  // Tips secondary Extra menu button
  Tips = new TitleButton(
      titleMenu.TipsButtonId, titleMenu.TipsSprite,
      titleMenu.TipsHighlightSprite, nullSprite,
      glm::vec2(titleMenu.SecondaryFirstItemHighlightOffsetX,
                (titleMenu.ItemYBase + (3 * titleMenu.ItemPadding))));
  setupBtn(Tips, onClick, ExtraItems, FDIR_RIGHT);

  // Library secondary Extra menu button
  Library = new TitleButton(
      titleMenu.LibraryButtonId, titleMenu.LibrarySprite,
      titleMenu.LibraryHighlightSprite, nullSprite,
      glm::vec2(titleMenu.SecondarySecondItemHighlightOffsetX,
                (titleMenu.ItemYBase + (3 * titleMenu.ItemPadding))));
  setupBtn(Library, onClick, ExtraItems, FDIR_RIGHT);

  // EndingList secondary Extra menu button
  EndingList = new TitleButton(
      titleMenu.EndingListButtonId, titleMenu.EndingListSprite,
      titleMenu.EndingListHighlightSprite, nullSprite,
      glm::vec2(titleMenu.SecondaryThirdItemHighlightOffsetX,
                (titleMenu.ItemYBase + (3 * titleMenu.ItemPadding))));
  setupBtn(EndingList, onClick, ExtraItems, FDIR_RIGHT);

  // Start menu items offscreen
  MainItems->Move({-Profile::Game::Get().DesignWidth / 2, 0.0f});
  MenuLabel->Move({-Profile::Game::Get().DesignWidth / 2, 0.0f});
  ContinueItems->Move({-Profile::Game::Get().DesignWidth / 2, 0.0f});
  ExtraItems->Move({-Profile::Game::Get().DesignWidth / 2, 0.0f});

  PressToStartAnimation.DurationIn =
      titleMenuProfile.PressToStartAnimDurationIn;
  PressToStartAnimation.DurationOut =
      titleMenuProfile.PressToStartAnimDurationOut;
  PrimaryFadeAnimation.DurationIn = titleMenu.PrimaryFadeInDuration;
  PrimaryFadeAnimation.DurationOut = titleMenu.PrimaryFadeOutDuration;
  SecondaryFadeAnimation.DurationIn = titleMenu.SecondaryFadeInDuration;
  SecondaryFadeAnimation.DurationOut = titleMenu.SecondaryFadeOutDuration;
  SlideItemsAnimation.DurationIn = titleMenu.SlideItemsAnimationDurationIn;
  SlideItemsAnimation.DurationOut = titleMenu.SlideItemsAnimationDurationOut;

  const RectF viewport = Window->GetViewport();
  Texture pressToStartTransitionTexture;
  pressToStartTransitionTexture.LoadSolidColor(
      static_cast<int>(viewport.Width), static_cast<int>(viewport.Height), 0);
  PressToStartTransitionCapture.Sheet.Texture =
      pressToStartTransitionTexture.Submit();
  PressToStartTransitionCapture.Sheet.DesignWidth = viewport.Width;
  PressToStartTransitionCapture.Sheet.DesignHeight = viewport.Height;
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
      PressToStartAnimation.StartIn(true);
    }
  }
}
void TitleMenu::Hide() {
  if (State != Hidden) {
    State = Hidden;
    MainItems->Hide();
    if (SlideItemsAnimation.IsIn()) {
      SlideItemsAnimation.Progress = 0.0f;
      MainItems->Move({-Profile::Game::Get().DesignWidth / 2, 0.0f});
      MenuLabel->Move({-Profile::Game::Get().DesignWidth / 2, 0.0f});
      if (CurrentSubMenu) {
        CurrentSubMenu->Move({-Profile::Game::Get().DesignWidth / 2, 0.0f});
      }
    }
    if (CurrentSubMenu) {
      CurrentSubMenu->HasFocus = false;
      if (CurrentSubMenu == ContinueItems) {
        HideContinueItems();
      } else if (CurrentSubMenu == ExtraItems) {
        HideExtraItems();
      }
    }
    if (PrimaryFadeAnimation.IsIn()) {
      PrimaryFadeAnimation.Progress = 0.0f;
    }
    if (SecondaryFadeAnimation.IsIn()) {
      SecondaryFadeAnimation.Progress = 0.0f;
    }
    MenuLabel->Hide();
    if (LastFocusedMenu != nullptr) {
      UI::FocusedMenu = LastFocusedMenu;
      LastFocusedMenu->IsFocused = true;
    } else {
      UI::FocusedMenu = nullptr;
    }
    IsFocused = false;
    AllowsScriptInput = true;
    SubMenuState = Hidden;
  }
}

void TitleMenu::UpdateInput(float dt) {
  auto currentState = LookupTitleMenuState(ScrWork[SW_TITLEMODE]);

  if (currentState == SubMenu || currentState == ClearList ||
      currentState == Main) {
    if (!InputLocked && !PrevInputLocked) {
      if (SlideItemsAnimation.State == AnimationState::Playing ||
          SecondaryFadeAnimation.State == AnimationState::Playing ||
          PrimaryFadeAnimation.State == AnimationState::Playing ||
          TitleAnimation.State == AnimationState::Playing ||
          (CurrentlyFocusedElement != nullptr &&
           (static_cast<TitleButton*>(CurrentlyFocusedElement)
                    ->ChoiceBlinkAnimation.State == AnimationState::Playing ||
            static_cast<TitleButton*>(CurrentlyFocusedElement)
                    ->HighlightAnimation.State == AnimationState::Playing)) ||
          SubMenuState != Hidden) {
        InputLocked = true;
      }
    } else if (InputLocked && PrevInputLocked) {
      if (SlideItemsAnimation.State == AnimationState::Stopped &&
          SecondaryFadeAnimation.State == AnimationState::Stopped &&
          PrimaryFadeAnimation.State == AnimationState::Stopped &&
          TitleAnimation.State == AnimationState::Stopped &&
          (CurrentlyFocusedElement != nullptr &&
           (static_cast<TitleButton*>(CurrentlyFocusedElement)
                    ->ChoiceBlinkAnimation.State == AnimationState::Stopped &&
            static_cast<TitleButton*>(CurrentlyFocusedElement)
                    ->HighlightAnimation.State == AnimationState::Stopped)) &&
          SubMenuState == Hidden) {
        InputLocked = false;
      }
    }

    if (InputLocked != PrevInputLocked) {
      for (auto* menu : {MainItems, ContinueItems, ExtraItems}) {
        for (auto& item : menu->Children) {
          item->Enabled = !InputLocked;
        }
      }
      PrevInputLocked = InputLocked;
      if (CurrentSubMenu != nullptr) {
        CurrentSubMenu->HasFocus = !InputLocked;
      } else {
        MainItems->HasFocus = !InputLocked;
        AllowsScriptInput = !InputLocked;
      }
    }
  }

  if (InputLocked) return;

  if (CurrentSubMenu && !CurrentSubMenu->HasFocus) return;

  const bool buttonHighlightAnimationPlaying =
      CurrentlyFocusedElement &&
      static_cast<TitleButton*>(CurrentlyFocusedElement)
          ->HighlightAnimation.IsPlaying();
  if (IsFocused && !buttonHighlightAnimationPlaying) {
    Menu::UpdateInput(dt);
    if (MainItems->HasFocus && !CurrentSubMenu) {
      MainItems->UpdateInput(dt);
    }
    if (CurrentSubMenu) {
      CurrentSubMenu->UpdateInput(dt);
    }
  }

  if (CurrentSubMenu && SecondaryFadeAnimation.IsIn()) {
    if ((PADinputButtonWentDown & PAD1B || PADinputMouseWentDown & PAD1B) &&
        CurrentSubMenu->VisibilityState != Hidden && CurrentSubMenu->HasFocus) {
      Audio::PlayInGroup(Audio::ACG_SE, "sysse", 3, false, 0);
      CurrentlyFocusedElement->Enabled = false;
      SecondaryFadeAnimation.StartOut();
      if (CurrentSubMenu == ContinueItems) {
        ContinueItems->Move(
            glm::vec2(-Profile::Game::Get().DesignWidth / 2, 0.0f),
            SecondaryFadeAnimation.DurationOut);
      }
      if (CurrentSubMenu == ExtraItems) {
        ExtraItems->Move(glm::vec2(-Profile::Game::Get().DesignWidth / 2, 0.0f),
                         SecondaryFadeAnimation.DurationOut);
      }
    }
  }
}

void TitleMenu::Update(float dt) {
  UpdateInput(dt);
  PressToStartAnimation.Update(dt);
  PrimaryFadeAnimation.Update(dt);
  SecondaryFadeAnimation.Update(dt);
  TitleAnimation.Update(dt);
  TitleAnimationSprite.Position = {0.0f, 0.0f};
  SlideItemsAnimation.Update(dt);

  if (!IsFocused) {
    MainItems->HasFocus = false;
    ContinueItems->HasFocus = false;
    ExtraItems->HasFocus = false;
  }

  MainItems->Update(dt);
  MenuLabel->Update(dt);
  ContinueItems->Update(dt);
  ExtraItems->Update(dt);
  auto mode = LookupTitleMenuState(ScrWork[SW_TITLEMODE]);

  PressToStartTransitionCaptureSet &= mode == StartTransition;

  if (GetFlag(SF_TITLEMODE)) {
    Show();
  } else {
    Hide();
  }

  if (State != Hidden && GetFlag(SF_TITLEMODE)) {
    switch (mode) {
      case PressToStart: {
        if (PressToStartAnimation.LoopMode !=
            AnimationLoopMode::ReverseDirection) {
          PressToStartAnimation.LoopMode = AnimationLoopMode::ReverseDirection;
          PressToStartAnimation.StartOut();
        }
      } break;
      case StartTransition: {
        ExplodeScreenUpdate();
      } break;
      case Main: {
        MainMenuUpdate();
      } break;
      case FadingOut: {
        ReturnToMenuUpdate();
      } break;
      case SubMenu:
      case ClearList: {
        SubMenuUpdate();
      } break;
      default: {
        ImpLog(LogLevel::Info, LogChannel::General,
               "Unexpected title menu state: {}\n", mode);
      }
    }
    if (SubMenuState == Hiding && ScrWork[SW_SYSSUBMENUCT] == 0) {
      SubMenuState = Hidden;
    } else if (SubMenuState == Showing && ScrWork[SW_SYSSUBMENUCT] == 32) {
      SubMenuState = Shown;
      IsFocused = true;
    }
    IsExploding &= mode == StartTransition;
  }
}

void TitleMenu::ExplodeScreenUpdate() {
  if (SlideItemsAnimation.IsIn()) {
    SlideItemsAnimation.Progress = 0.0f;
    MenuLabel->Move({-Profile::Game::Get().DesignWidth / 2, 0.0f});
    MainItems->Move({-Profile::Game::Get().DesignWidth / 2, 0.0f});
    MainItems->HasFocus = false;
  }
  if (PrimaryFadeAnimation.IsIn()) {
    PrimaryFadeAnimation.Progress = 0.0f;
  }
  if (SecondaryFadeAnimation.IsIn()) {
    SecondaryFadeAnimation.Progress = 0.0f;
  }

  if (PressToStartAnimation.Direction != AnimationDirection::Out ||
      PressToStartAnimation.LoopMode != AnimationLoopMode::Stop) {
    PressToStartAnimation.Direction = AnimationDirection::Out;
    PressToStartAnimation.LoopMode = AnimationLoopMode::Stop;
    PressToStartAnimation.StartOut();
  }

  if (TitleAnimation.IsOut() && !IsExploding) {
    TitleAnimation.StartIn(true);
    IsExploding = true;
    EverExploded = true;
  }
  if (TitleAnimation.IsIn() && !IsExploding) {
    TitleAnimation.StartOut(false);
    IsExploding = true;
  }
  TitleAnimationSprite.Show = true;
  TitleAnimationSprite.Face =
      (int)((Profile::CCLCC::TitleMenu::Get().TitleAnimationStartFrame +
             (Profile::CCLCC::TitleMenu::Get().TitleAnimationFrameCount *
              TitleAnimation.Progress)) *
            65536);
  TitleAnimationSprite.UpdateStatesToDraw();
}

void TitleMenu::ReturnToMenuUpdate() {
  if (MainItems->VisibilityState == Hidden) {
    InputLocked = false;
    CurrentlyFocusedElement = NewGame;
    for (auto& item : MainItems->Children) {
      if (item == NewGame) continue;  // Skip NewGame button
      item->HasFocus = false;
    }
    MainItems->Show();
    IsFocused = true;
  }
  PrimaryFadeAnimation.Progress = 1.0f;
  if (SlideItemsAnimation.IsOut()) {
    MainItems->Move({Profile::Game::Get().DesignWidth / 2, 0.0f});
    static_cast<Widget*>(MenuLabel)->Move(
        {Profile::Game::Get().DesignWidth / 2, 0.0f});
    SlideItemsAnimation.Progress = 1.0f;
  }
}

void TitleMenu::MainMenuUpdate() {
  if (IsFocused) {
    MainItems->HasFocus = true;
  }
  MainItems->Tint.a =
      glm::smoothstep(0.0f, 1.0f, PrimaryFadeAnimation.Progress);
  ContinueItems->Tint.a =
      glm::smoothstep(0.0f, 1.0f, SecondaryFadeAnimation.Progress);
  ExtraItems->Tint.a =
      glm::smoothstep(0.0f, 1.0f, SecondaryFadeAnimation.Progress);

  TitleAnimationSprite.Show = false;

  if (SlideItemsAnimation.IsOut()) {
    MainItems->Move({Profile::Game::Get().DesignWidth / 2, 0.0f},
                    SlideItemsAnimation.DurationIn);
    static_cast<Widget*>(MenuLabel)->Move(
        {Profile::Game::Get().DesignWidth / 2, 0.0f},
        SlideItemsAnimation.DurationIn);
    SlideItemsAnimation.StartIn();
  }

  if (PrimaryFadeAnimation.IsOut()) {
    PrimaryFadeAnimation.StartIn();
  }

  if (MainItems->VisibilityState == Hidden) {
    MainItems->FocusLock = false;
    MainItems->Show();
  }

  if (SlideItemsAnimation.IsIn() && PrimaryFadeAnimation.IsIn() &&
      CurrentlyFocusedElement == nullptr) {
    MainItems->FocusLock = true;
    NewGame->Enabled = true;
    NewGame->HasFocus = true;
    NewGame->HighlightAnimation.Progress = 1.0f;
    NewGame->PrevFocusState = true;
    CurrentlyFocusedElement = NewGame;
    InputLocked = false;
    IsFocused = true;
  }

  if (SecondaryFadeAnimation.IsOut() && CurrentSubMenu) {
    if (CurrentSubMenu == ContinueItems) {
      HideContinueItems();
    } else if (CurrentSubMenu == ExtraItems) {
      HideExtraItems();
    }
  }
}

void TitleMenu::SubMenuUpdate() {
  MainItems->HasFocus = false;
  MainItems->Tint.a =
      glm::smoothstep(0.0f, 1.0f, PrimaryFadeAnimation.Progress);
  ContinueItems->Tint.a =
      glm::smoothstep(0.0f, 1.0f, SecondaryFadeAnimation.Progress);
  ExtraItems->Tint.a =
      glm::smoothstep(0.0f, 1.0f, SecondaryFadeAnimation.Progress);
  const auto& game = Profile::Game::Get();
  if (ScrWork[SW_SYSSUBMENUCT] == 0 && SubMenuState == Hidden) {
    PrimaryFadeAnimation.StartOut();
    SecondaryFadeAnimation.StartOut();
    AllowsScriptInput = false;
    if (SlideItemsAnimation.IsIn()) {
      SlideItemsAnimation.StartOut();
      MainItems->Move({-game.DesignWidth / 2, 0.0f},
                      SlideItemsAnimation.DurationOut);
      static_cast<Widget*>(MenuLabel)->Move({-game.DesignWidth / 2, 0.0f},
                                            SlideItemsAnimation.DurationOut);
      if (CurrentSubMenu) {
        CurrentSubMenu->Move({-game.DesignWidth / 2, 0.0f},
                             SlideItemsAnimation.DurationOut);
        CurrentSubMenu->HasFocus = false;
      }
    }

    SubMenuState = Showing;
  } else if (ScrWork[SW_SYSSUBMENUCT] < 32 && SubMenuState == Shown) {
    SlideItemsAnimation.StartIn();
    PrimaryFadeAnimation.StartIn();
    SecondaryFadeAnimation.StartIn();
    AllowsScriptInput = false;
    MainItems->Move({game.DesignWidth / 2, 0.0f},
                    SlideItemsAnimation.DurationIn);
    static_cast<Widget*>(MenuLabel)->Move({game.DesignWidth / 2, 0.0f},
                                          SlideItemsAnimation.DurationIn);
    if (CurrentSubMenu) {
      CurrentSubMenu->HasFocus = false;
      CurrentSubMenu->Move({game.DesignWidth / 2, 0.0f},
                           SlideItemsAnimation.DurationIn);
    }
    SubMenuState = Hiding;
  }
}

void TitleMenu::Render() {
  if (State == Hidden || !GetFlag(SF_TITLEMODE)) return;

  /*
    We have to make sure that the drawing of the smoke and the overlay is passed
    along between the title/system menu and the sub menu frame-perfectly.

    Relying on ScrWork[SW_SYSSUBMENUCT] does not work for this end because the
    menus are updated before the VM is updated, but are only rendered after the
    VM is updated. As such, there would always be a single frame where the sub
    menu is either Hidden too late or Showing too soon, rendering the overlay
    either twice or not at all.

    Relying on IsFocused or UI::FocusedMenu is similarly faulty because the
    title menu is set to focused when the sub menu is still hiding (during which
    the sub menu should still render the overlay).

    I have landed on this method, which uses ScrWork[SW_SYSSUBMENUNO] to query
    the current menu's state, and render the overlay on the title menu iff there
    is not a sub menu active or it is not hidden. Similarly, each sub menu
    renders the overlay iff ScrWork[SW_SYSSUBMENUNO] is its respective index.

    TODO: See if ScrWork[SW_SYSSUBMENUCT] would just kinda work if the menu
    update calls are moved to the VM instructions.
  */
  const static std::array<const Menu*, 12> submenuPtrs{
      SaveMenuPtr,       // 0
      BacklogMenuPtr,    // 1
      TipsMenuPtr,       // 2
      SaveMenuPtr,       // 3
      SaveMenuPtr,       // 4
      OptionsMenuPtr,    // 5
      nullptr,           // 6
      ClearListMenuPtr,  // 7
      LibraryMenuPtr,    // 8
      nullptr,           // 9
      nullptr,           // 10
      HelpMenuPtr,       // 11
  };
  const int submenuNo = ScrWork[SW_SYSSUBMENUNO];
  const Menu* const currentActiveMenu =
      (0 <= submenuNo && submenuNo < std::ssize(submenuPtrs))
          ? submenuPtrs[submenuNo]
          : nullptr;
  const bool renderOverlay =
      currentActiveMenu == nullptr || currentActiveMenu->State == Hidden;
  auto mode = LookupTitleMenuState(ScrWork[SW_TITLEMODE]);
  const auto& titleMenu = Profile::CCLCC::TitleMenu::Get();
  const auto& systemMenu = Profile::CCLCC::SystemMenu::Get();
  switch (mode) {
    case PressToStart: {
      Renderer->DrawSprite(titleMenu.BackgroundSprite, glm::vec2(0.0f));

      if (renderOverlay) {
        CommonMenu::DrawOverlay();
        CommonMenu::DrawSmoke(systemMenu.SmokeOpacityNormal);
      }

      DrawStartButton();
      Renderer->DrawSprite(titleMenu.CopyrightTextSprite,
                           titleMenu.CopyrightTextPos);
      Renderer->DrawQuad(
          RectF(0.0f, 0.0f, Profile::Game::Get().DesignWidth,
                Profile::Game::Get().DesignHeight),
          glm::vec4(1.0f, 1.0f, 1.0f, 1.0f - ScrWork[SW_TITLEDISPCT] / 60.0f));
    } break;

    case StartTransition: {
      if (!PressToStartTransitionCaptureSet) {
        Renderer->DrawSprite(titleMenu.BackgroundSprite, {0.0f, 0.0f});
        PressToStartTransitionCaptureSet = true;
      } else {
        Renderer->DrawSprite(PressToStartTransitionCapture, {0.0f, 0.0f});
      }

      Renderer->DrawSprite(titleMenu.MainBackgroundSprite, {0.0f, 0.0f},
                           {1.0f, 1.0f, 1.0f, TitleAnimation.Progress});
      TitleAnimationSprite.Render(-1);

      Renderer->CaptureScreencap(PressToStartTransitionCapture);

      if (renderOverlay) {
        CommonMenu::DrawOverlay();
        CommonMenu::DrawSmoke(systemMenu.SmokeOpacityNormal);
      }

      DrawStartButton(1.0f - TitleAnimation.Progress);
      Renderer->DrawSprite(titleMenu.CopyrightTextSprite,
                           titleMenu.CopyrightTextPos,
                           {1.0f, 1.0f, 1.0f, 1.0f - TitleAnimation.Progress});
    } break;

    case Main: {
      Renderer->DrawSprite(titleMenu.MainBackgroundSprite, {0.0f, 0.0f});

      Extra->Tint = (GetFlag(SF_CLR_FLAG))
                        ? MainItems->Tint
                        : RgbIntToFloat(titleMenu.ExtraDisabledTint);
      MenuLabel->Render();
      MainItems->Render();
      ContinueItems->Render();
      ExtraItems->Render();

      if (renderOverlay) {
        CommonMenu::DrawOverlay();
        CommonMenu::DrawSmoke(systemMenu.SmokeOpacityNormal);
      }
    } break;

    case FadingIn:
    case FadingOut: {
      Renderer->DrawSprite(titleMenu.MainBackgroundSprite, {0.0f, 0.0f});

      Extra->Tint = (GetFlag(SF_CLR_FLAG))
                        ? MainItems->Tint
                        : RgbIntToFloat(titleMenu.ExtraDisabledTint);
      MenuLabel->Render();
      MainItems->Render();
      ContinueItems->Render();
      ExtraItems->Render();

      if (renderOverlay) {
        CommonMenu::DrawOverlay();
        CommonMenu::DrawSmoke(systemMenu.SmokeOpacityNormal *
                              (1.0f - ScrWork[SW_TITLEDISPCT] / 32.0f));
      }
      // FadingIn is used only on switch and it increments CT instead on
      // decrementing in that FSM state
      const auto ct = (mode == FadingOut) ? ScrWork[SW_TITLEDISPCT]
                                          : 32 - ScrWork[SW_TITLEDISPCT];

      Renderer->DrawQuad(RectF(0.0f, 0.0f, Profile::Game::Get().DesignWidth,
                               Profile::Game::Get().DesignHeight),
                         {0.0f, 0.0f, 0.0f, ct / 32.0f});
    } break;

    case SubMenu:
    case ClearList: {
      Renderer->DrawSprite(titleMenu.MainBackgroundSprite, {0.0f, 0.0f});

      MenuLabel->Render();
      MainItems->Render();
      ContinueItems->Render();
      ExtraItems->Render();

      if (renderOverlay) {
        CommonMenu::DrawOverlay();
        CommonMenu::DrawSmoke(systemMenu.SmokeOpacityNormal *
                              SlideItemsAnimation.Progress);
      }
    } break;

    case InitialFade: {
      const float progress = ScrWork[SW_TITLEDISPCT] / 32.0f;

      Renderer->DrawSprite(titleMenu.BackgroundSprite, {0.0f, 0.0f});

      if (renderOverlay) {
        CommonMenu::DrawOverlay();
        CommonMenu::DrawSmoke(systemMenu.SmokeOpacityNormal * progress);
      }

      Renderer->DrawSprite(titleMenu.CopyrightTextSprite,
                           titleMenu.CopyrightTextPos,
                           {1.0f, 1.0f, 1.0f, progress});
    } break;
    default: {
      ImpLog(LogLevel::Info, LogChannel::General,
             "Unexpected title menu state: {}\n", mode);
    }
  }

  int maskAlpha = ScrWork[SW_TITLEMASKALPHA];
  glm::vec4 col = ScrWorkGetColor(SW_TITLEMASKCOLOR);
  col.a = glm::min(maskAlpha / 255.0f, 1.0f);
  Renderer->DrawQuad(RectF(0.0f, 0.0f, Profile::Game::Get().DesignWidth,
                           Profile::Game::Get().DesignHeight),
                     col);
}

void TitleMenu::DrawStartButton(const float alpha) {
  const float animationAlpha =
      glm::smoothstep(0.0f, 1.0f, PressToStartAnimation.Progress);
  const float clampedAlpha = std::max(0.0f, animationAlpha - (1.0f - alpha));
  Renderer->DrawSprite(Profile::TitleMenu::Get().PressToStartSprite,
                       Profile::TitleMenu::Get().PressToStartPos,
                       {1.0f, 1.0f, 1.0f, clampedAlpha});
}

void TitleMenu::ShowContinueItems() {
  ContinueItems->Show();
  ContinueItems->Tint.a = 0.0f;
  MainItems->HasFocus = false;
  CurrentlyFocusedElement = Load;
  CurrentSubMenu = ContinueItems;
  Load->HasFocus = true;
  Load->Enabled = false;
  QuickLoad->Enabled = false;
  Continue->Enabled = false;
  SecondaryFadeAnimation.StartIn();

  const auto& titleMenu = Profile::CCLCC::TitleMenu::Get();
  Extra->Move(glm::vec2(0.0f, titleMenu.ItemPadding));
  Config->Move(glm::vec2(0.0f, titleMenu.ItemPadding));
  Help->Move(glm::vec2(0.0f, titleMenu.ItemPadding));
  if (Exit.has_value())
    Exit->get().Move(glm::vec2(0.0f, titleMenu.ItemPadding));
  ContinueItems->Move(glm::vec2(Profile::Game::Get().DesignWidth / 2, 0.0f),
                      SecondaryFadeAnimation.DurationOut);
}

void TitleMenu::HideContinueItems() {
  ContinueItems->Hide();
  MainItems->HasFocus = true;
  CurrentlyFocusedElement = Continue;
  CurrentSubMenu = nullptr;
  AllowsScriptInput = true;
  const auto& titleMenu = Profile::CCLCC::TitleMenu::Get();
  Extra->Move(glm::vec2(0.0f, -titleMenu.ItemPadding));
  Config->Move(glm::vec2(0.0f, -titleMenu.ItemPadding));
  Help->Move(glm::vec2(0.0f, -titleMenu.ItemPadding));
  if (Exit.has_value())
    Exit->get().Move(glm::vec2(0.0f, -titleMenu.ItemPadding));
}

void TitleMenu::ShowExtraItems() {
  ExtraItems->Show();
  ExtraItems->Tint.a = 0.0f;
  MainItems->HasFocus = false;
  CurrentlyFocusedElement = Tips;
  CurrentSubMenu = ExtraItems;
  Tips->HasFocus = true;
  Tips->Enabled = false;
  Extra->Enabled = false;
  SecondaryFadeAnimation.StartIn();

  Config->Move(glm::vec2(0, Profile::CCLCC::TitleMenu::Get().ItemPadding));
  Help->Move(glm::vec2(0, Profile::CCLCC::TitleMenu::Get().ItemPadding));
  if (Exit.has_value())
    Exit->get().Move(
        glm::vec2(0, Profile::CCLCC::TitleMenu::Get().ItemPadding));
  ExtraItems->Move({Profile::Game::Get().DesignWidth / 2, 0.0f},
                   SecondaryFadeAnimation.DurationIn);
}

void TitleMenu::HideExtraItems() {
  ExtraItems->Hide();
  MainItems->HasFocus = true;
  CurrentlyFocusedElement = Extra;
  Extra->HasFocus = true;
  CurrentSubMenu = nullptr;
  AllowsScriptInput = true;
  Config->Move(glm::vec2(0, -Profile::CCLCC::TitleMenu::Get().ItemPadding));
  Help->Move(glm::vec2(0, -Profile::CCLCC::TitleMenu::Get().ItemPadding));
  if (Exit.has_value())
    Exit->get().Move(
        glm::vec2(0, -Profile::CCLCC::TitleMenu::Get().ItemPadding));
  Config->Enabled = true;
  Help->Enabled = true;
}

}  // namespace CCLCC
}  // namespace UI
}  // namespace Impacto