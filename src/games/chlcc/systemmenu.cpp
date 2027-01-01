#include "systemmenu.h"
#include "savemenu.h"

#include "../../profile/game.h"
#include "../../renderer/renderer.h"
#include "../../ui/ui.h"
#include "../../vm/interface/input.h"
#include "../../inputsystem.h"
#include "../../profile/ui/systemmenu.h"
#include "../../ui/widgets/chlcc/systemmenuentrybutton.h"

#include "../../profile/games/chlcc/systemmenu.h"
#include "../../profile/games/chlcc/commonmenu.h"
#include "../../profile/games/chlcc/backlogmenu.h"
#include "../../profile/games/chlcc/savemenu.h"
#include "../../profile/games/chlcc/optionsmenu.h"
#include "../../profile/games/chlcc/tipsmenu.h"
#include "../../profile/games/chlcc/trophymenu.h"

namespace Impacto {
namespace UI {
namespace CHLCC {

using namespace Impacto::Profile::ScriptVars;
using namespace Impacto::Vm::Interface;
using namespace Impacto::UI::Widgets::CHLCC;
using namespace Impacto::Input;

void SystemMenu::MenuButtonOnClick(Widgets::Button* target) {
  target->Hovered = false;
  if (static_cast<SystemMenuEntryButton*>(target)->IsLocked) {
    // Yep, that's similar to how it's done in the binary
    // Binary checks for button state and if it's locked, PADone is modified
    // like button press never happened, and then script reads inputs
    PADinputButtonWentDown = PADinputButtonWentDown & ~PAD1A;
    PADinputMouseWentDown = PADinputMouseWentDown & ~PAD1A;
    return;
  }

  ScrWork[SW_SYSMENUCNO] = target->Id;
  // Make the Id match the save menu mode (5th button would be Quick Load which
  // is case 0)
  UI::SaveMenuPtr->ActiveMenuType =
      magic_enum::enum_cast<SaveMenuPageType>(target->Id % 4);
  ChoiceMade = true;
}

SystemMenu::SystemMenu() : CommonMenu(false) {
  const auto& systemMenu = Profile::CHLCC::SystemMenu::Get();
  CurrentColor = systemMenu.BackgroundColor;
  SubItemsTransition = MenuTransition;
  auto onClick = [this](auto* btn) { return MenuButtonOnClick(btn); };

  MainItems = new Widgets::Group(this);

  const auto& systemMenuProfile = Profile::SystemMenu::Get();
  for (int i = 0; i < systemMenuProfile.MenuEntriesNum; i++) {
    SystemMenuEntryButton* menuButton = new SystemMenuEntryButton(
        i, systemMenuProfile.MenuEntriesSprites[i],
        systemMenuProfile.MenuEntriesSprites[i],
        RgbIntToFloat(systemMenu.FocusTint), Sprite(),
        systemMenu.MenuEntriesPositions[i],
        RectF(systemMenu.MenuEntriesPositions[i].x - 30,
              (i + 1) * systemMenu.MenuSelectionDotMultiplier +
                  systemMenu.MenuSelectionPosition.y - 14,
              300, 40));

    menuButton->OnClickHandler = onClick;
    MainItems->Add(menuButton, FDIR_DOWN);
  }
  MainItems->Children[0]->SetFocus(
      MainItems->Children[systemMenuProfile.MenuEntriesNum - 1], FDIR_UP);
  MainItems->Children[systemMenuProfile.MenuEntriesNum - 1]->SetFocus(
      MainItems->Children[0], FDIR_DOWN);
}

void SystemMenu::Show() {
  if (State != Shown) {
    State = Showing;
    MenuTransition.StartIn();
    if (UI::FocusedMenu != 0) {
      LastFocusedMenu = UI::FocusedMenu;
      LastFocusedMenu->IsFocused = false;
    }
    IsFocused = true;
    UI::FocusedMenu = this;

    SubItemShow();
  }

  bool noFreeSlots = SaveSystem::MaxSaveEntries ==
                     SaveSystem::Implementation->GetLockedQuickSaveCount();
  SetFlag(SF_SAVEALLPROTECTED, noFreeSlots);
}

void SystemMenu::Hide() {
  if (State != Hidden) {
    const bool isLoading = GetFlag(SF_RESTARTMASK);
    if (isLoading) {
      State = Hidden;
      MenuTransition.Finish(AnimationDirection::Out);
    } else {
      State = Hiding;
      MenuTransition.StartOut();
    }
    SubItemsHide(isLoading);
    if (LastFocusedMenu != 0) {
      UI::FocusedMenu = LastFocusedMenu;
      LastFocusedMenu->IsFocused = true;
    } else {
      UI::FocusedMenu = 0;
    }
    IsFocused = false;
  }
}

void SystemMenu::SubItemsHide(bool instantHide) {
  if (SubItemsState != Hidden) {
    if (instantHide) {
      SubItemsState = Hidden;
      SubItemsTransition.Finish(AnimationDirection::Out);
    } else {
      SubItemsState = Hiding;
      SubItemsTransition.StartOut(true);
    }
  }
  if (CurrentlyFocusedElement) {
    auto* btn = static_cast<Widgets::Button*>(CurrentlyFocusedElement);
    if (btn) {
      LastFocusedButtonId = btn->Id;
    }
  }
}
void SystemMenu::SubItemShow() {
  if (SubItemsState != Shown) {
    SubItemsState = Showing;
    SubItemsTransition.StartIn(true);
    MainItems->Show();
    SelectAnimation.StartIn(true);
  }
  if (LastFocusedButtonId &&
      *LastFocusedButtonId < Profile::SystemMenu::Get().MenuEntriesNum) {
    CurrentlyFocusedElement = MainItems->Children[*LastFocusedButtonId];
    CurrentlyFocusedElement->HasFocus = true;
  } else if (!CurrentlyFocusedElement) {
    AdvanceFocus(FDIR_DOWN);
  }
}

void SystemMenu::Update(float dt) {
  UpdateInput(dt);
  const bool isSysMenuOpen = GetFlag(SF_SYSTEMMENU);
  const int sysMenuCt = ScrWork[SW_SYSMENUCT];
  if (ShouldHide(SF_SYSTEMMENU, State)) {
    Hide();
  } else if (ShouldShow(SF_SYSTEMMENU, State)) {
    Show();
  }

  // this branch is only for hiding sub items when menu is open
  if (isSysMenuOpen && State == Shown) {
    if (UI::FocusedMenu != this && SubItemsState == Shown &&
        UI::SysMesBox::MsgBoxes.empty()) {
      const bool isLoading = GetFlag(SF_RESTARTMASK);
      SubItemsHide(isLoading);
    } else if (UI::FocusedMenu == this && SubItemsState == Hidden) {
      SubItemShow();
    }
  }

  if (MenuTransition.IsOut() && sysMenuCt == 0 && State == Hiding) {
    MainItems->Hide();
    State = Hidden;
    if (CurrentlyFocusedElement) {
      CurrentlyFocusedElement->HasFocus = false;
      CurrentlyFocusedElement = nullptr;
    }
  } else if (MenuTransition.IsIn() && sysMenuCt == 10000 && State == Showing) {
    State = Shown;
  }

  if (SubItemsTransition.IsOut() && SubItemsState == Hiding) {
    MainItems->Hide();
    if (CurrentlyFocusedElement) {
      CurrentlyFocusedElement->HasFocus = false;
      CurrentlyFocusedElement = nullptr;
    }
    SubItemsState = Hidden;
  } else if (SubItemsTransition.IsIn() && SubItemsState == Showing) {
    SubItemsState = Shown;
  }

  if (SubItemsState != Hidden) {
    SubItemsTransition.Update(dt);
    UpdateRightTitle();
  }

  if (State != Hidden) {
    MenuTransition.Update(dt);
    if (MenuTransition.Direction == AnimationDirection::Out &&
        MenuTransition.Progress <= 0.72f) {
      TitleFade.StartOut();
    } else if (MenuTransition.IsIn() &&
               (TitleFade.Direction == AnimationDirection::In ||
                TitleFade.IsOut())) {
      TitleFade.StartIn();
    }
    TitleFade.Update(dt);

    UpdateTitles();

    bool savesDisabled = GetFlag(SF_SAVEDISABLE);
    bool noFreeSlots = SaveSystem::MaxSaveEntries ==
                       SaveSystem::Implementation->GetLockedQuickSaveCount();
    bool quickSaveLockState =
        savesDisabled || SaveSystem::HasQSavedOnCurrentLine() || noFreeSlots;
    static_cast<SystemMenuEntryButton*>(
        MainItems->Children[static_cast<size_t>(MenuItems::QuickSave)])
        ->IsLocked = quickSaveLockState;
    static_cast<SystemMenuEntryButton*>(
        MainItems->Children[static_cast<size_t>(MenuItems::Save)])
        ->IsLocked = savesDisabled;
  }

  auto* btn = static_cast<Widgets::Button*>(CurrentlyFocusedElement);
  if (btn) {
    IndexOfActiveButton = btn->Id;
  }
  if (State != Hidden) {
    // These animations should update when sysmenu is unfocused (fading to
    // submenu/showing sysmesbox)
    UpdateSmoothSelection(dt);
    SelectAnimation.Update(dt);
    UpdateRunningSelectedLabel(dt);
    if (IsFocused) {
      MainItems->UpdateInput(dt);
      MainItems->Update(dt);

      if ((CurrentInputDevice == Device::Mouse ||
           CurrentInputDevice == Device::Touch) &&
          ((PADinputMouseWentDown & PAD1A))) {
        bool noButtonsHovered = true;
        for (auto child : MainItems->Children) {
          auto button = static_cast<SystemMenuEntryButton*>(child);
          if (button->Hovered) {
            noButtonsHovered = false;
            break;
          }
        }

        if (noButtonsHovered) {
          PADinputMouseWentDown = PADinputMouseWentDown & ~PAD1A;
          PADinputButtonWentDown = PADinputButtonWentDown & ~PAD1A;
        }
      }
    }
  }
}

void SystemMenu::Render() {
  if (State == Hidden) return;
  const auto& systemMenu = Profile::CHLCC::SystemMenu::Get();
  CommonMenu::DrawSysMenu(GetCurrentBgColor(), systemMenu.CircleSprite,
                          systemMenu.MainMenuTitleText,
                          systemMenu.MenuTitleTextAngle);
  if (SubItemsState == Hidden) return;

  if (MenuTransition.Progress < 0.22f) return;

  CommonMenu::DrawButtonPrompt(systemMenu.MenuButtonPrompt,
                               systemMenu.MenuButtonPromptPosition,
                               SubItemsTransition);

  glm::vec2 offset = SubItemsTransition.GetPageOffset();
  if (IndexOfActiveButton >= 0 && State != Hidden) {
    DrawRunningSelectedLabel(SelectionOffsetY +
                             systemMenu.MenuRunningSelectedLabelPosition.y +
                             offset.y);
  }

  Renderer->DrawSprite(systemMenu.Background,
                       glm::vec2(systemMenu.BackgroundPosition.x, offset.y));
  SelectAnimation.Draw(systemMenu.SelectMenuHeader,
                       systemMenu.SelectMenuHeaderPositions, offset);

  glm::vec3 tint = {1.0f, 1.0f, 1.0f};
  if (SubItemsState == Shown) {
    DrawLeftTitle(systemMenu.MainMenuTitleText,
                  glm::vec4(tint, TitleFade.Progress));
  }
  Renderer->DrawSprite(systemMenu.MenuItemsLine,
                       glm::vec2(systemMenu.MenuItemsLinePosition.x, offset.y));
  if (IndexOfActiveButton >= 0 && State != Hidden) {
    Renderer->DrawSprite(
        systemMenu.MenuSelectionDot,
        glm::vec2(
            systemMenu.MenuSelectionDotPosition.x,
            systemMenu.MenuSelectionDotPosition.y +
                IndexOfActiveButton * systemMenu.MenuSelectionDotMultiplier +
                +offset.y));
    Renderer->DrawSprite(systemMenu.MenuSelection,
                         glm::vec2(systemMenu.MenuSelectionPosition.x,
                                   systemMenu.MenuSelectionPosition.y +
                                       SelectionOffsetY + offset.y));
  }

  MainItems->MoveTo(offset);
  MainItems->Tint = glm::vec4(tint, 1.0f);
  MainItems->Render();
}

inline void SystemMenu::UpdateSmoothSelection(float dt) {
  float target = Profile::CHLCC::SystemMenu::Get().MenuSelectionDotMultiplier *
                 IndexOfActiveButton;
  SelectionOffsetY += (target - SelectionOffsetY) *
                      Profile::CHLCC::SystemMenu::Get().HoverLerpSpeed * dt;
}

inline void SystemMenu::UpdateRunningSelectedLabel(float dt) {
  CurrentRunningPosition +=
      Profile::CHLCC::SystemMenu::Get().SelectedLabelSpeed * dt;
  if (glm::abs(CurrentRunningPosition) >=
      Profile::CHLCC::SystemMenu::Get().MenuRunningSelectedLabel.Bounds.Width) {
    CurrentRunningPosition = Profile::CHLCC::SystemMenu::Get()
                                 .MenuRunningSelectedLabel.Bounds.Width -
                             glm::abs(CurrentRunningPosition);
  }
}

inline void SystemMenu::DrawRunningSelectedLabel(float offsetY) {
  float x = 0;
  const auto& systemMenu = Profile::CHLCC::SystemMenu::Get();
  for (int i = -1;
       i < (1280 / systemMenu.MenuRunningSelectedLabel.Bounds.Width) + 1; i++) {
    x = (i * (systemMenu.MenuRunningSelectedLabel.Bounds.Width - 3) +
         CurrentRunningPosition);
    Renderer->DrawSprite(
        systemMenu.MenuRunningSelectedLabel,
        glm::vec2(x, x * systemMenu.MenuRunningSelectedLabelAngle + offsetY));
  }
}

void SystemMenu::UpdateTitles() {
  // it also uses SelectAnimation for leftTitle
  if (SelectAnimation.Progress < 0.362f) {
    LeftTitlePos = glm::vec2(
        Profile::CHLCC::SystemMenu::Get().MenuTitleTextPosition.x,
        glm::mix(1.0f, Profile::Game::Get().DesignHeight + 1.0f,
                 1.01011f * std::sin(1.62223f * (SelectAnimation.Progress *
                                                 2.7604561455f) +
                                     3.152f) +
                     1.01012f));
  } else if (SelectAnimation.Progress > 0.637f) {
    LeftTitlePos = glm::vec2(
        Profile::CHLCC::SystemMenu::Get().MenuTitleTextPosition.x,
        glm::mix(
            -Profile::CHLCC::SystemMenu::Get().MainMenuTitleText.Bounds.Height,
            1.0f,
            1.01011f * std::sin(1.62223f * ((SelectAnimation.Progress *
                                             2.7604559169f) -
                                            1.774f) +
                                3.152f) +
                1.01012f));
  }

  if (MenuTransition.Progress <= 0.34f) return;

  RedTitleLabelPos = Profile::CHLCC::CommonMenu::Get().RedBarLabelPosition;

  if (MenuTransition.Progress >= 0.73f) return;

  RedTitleLabelPos +=
      glm::mix(Profile::CHLCC::CommonMenu::Get().DiagonalTitlesOffsetStart,
               Profile::CHLCC::CommonMenu::Get().DiagonalTitlesOffsetEnd,
               MenuTransition.Progress);
}

void SystemMenu::UpdateRightTitle() {
  if (SubItemsTransition.Progress <= 0.34f) return;

  RightTitlePos = Profile::CHLCC::SystemMenu::Get().MainMenuLabelRightPosition;

  if (SubItemsTransition.Progress >= 0.73f) return;
  RightTitlePos +=
      glm::mix(Profile::CHLCC::CommonMenu::Get().DiagonalTitlesOffsetStart,
               Profile::CHLCC::CommonMenu::Get().DiagonalTitlesOffsetEnd,
               SubItemsTransition.Progress);
}

glm::vec4 SystemMenu::GetCurrentBgColor() {
  const glm::vec4 sourceColor =
      RgbIntToFloat(Profile::CHLCC::SystemMenu::Get().BackgroundColor);
  if (UI::FocusedMenu != this) {
    if (GetFlag(SF_BACKLOGMENU)) {
      CurrentColor = Profile::CHLCC::BacklogMenu::Get().BackgroundColor;
    } else if (GetFlag(SF_SAVEMENU)) {
      CurrentColor = static_cast<SaveMenu*>(UI::SaveMenuPtr)->BackgroundColor;
    } else if (GetFlag(SF_OPTIONMENU)) {
      CurrentColor = Profile::CHLCC::OptionsMenu::Get().BackgroundColor;
    } else if (GetFlag(SF_TIPSMENU)) {
      CurrentColor = Profile::CHLCC::TipsMenu::Get().BackgroundColor;
    } else if (GetFlag(SF_ACHIEVEMENTMENU)) {
      CurrentColor = Profile::CHLCC::TrophyMenu::Get().BackgroundColor;
    } else {
      CurrentColor = Profile::CHLCC::SystemMenu::Get().BackgroundColor;
    }
  }
  glm::vec4 targetColor = RgbIntToFloat(CurrentColor);
  // crossfading from one color to another
  return glm::mix(targetColor, sourceColor, SubItemsTransition.Progress);
}

}  // namespace CHLCC
}  // namespace UI
}  // namespace Impacto