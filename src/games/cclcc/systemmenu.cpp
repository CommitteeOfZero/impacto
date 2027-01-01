#include "systemmenu.h"
#include <glm/common.hpp>
#include "../../profile/games/cclcc/systemmenu.h"
#include "../../renderer/renderer.h"
#include "../../ui/ui.h"
#include "../../vm/interface/input.h"
#include "../../inputsystem.h"
#include "../../profile/ui/systemmenu.h"
#include "../../profile/game.h"
#include "../../ui/widgets/cclcc/sysmenubutton.h"
#include "../../audio/audiosystem.h"

namespace Impacto {
namespace UI {
namespace CCLCC {

using namespace Impacto::Profile::ScriptVars;
using namespace Impacto::Vm::Interface;
using namespace Impacto::UI::Widgets::CCLCC;
using namespace Impacto::Input;

void SystemMenu::MenuButtonOnClick(Widgets::Button* target) {
  bool targetButtonLocked = static_cast<SysMenuButton*>(target)->IsLocked;
  Audio::PlayInGroup(Audio::ACG_SE, "sysse", targetButtonLocked ? 4 : 2, false,
                     0);
  if (targetButtonLocked) {
    // Yep, that's similar to how it's done in the binary
    // Binary checks for button state and if it's locked, PADone is modified
    // like button press never happened, and then script reads inputs
    PADinputButtonWentDown = PADinputButtonWentDown & ~PAD1A;
    PADinputMouseWentDown = PADinputMouseWentDown & ~PAD1A;
    return;
  }

  ScrWork[SW_SYSMENUCNO] = target->Id;
  ChoiceMade = true;
}

void SystemMenu::UpdateInput(float dt) {
  // prevents broken state for quick exiting from/entering to direct menus
  if ((State == Hiding || State == Showing) && IsFocused) {
    PADinputButtonWentDown = 0;
    PADinputMouseWentDown = 0;
  }
  if (!IsFocused || ScrWork[SW_SYSSUBMENUCT] > 0) return;
  const auto* const prevSelected = CurrentlyFocusedElement;
  Menu::UpdateInput(dt);
  MainItems->UpdateInput(dt);
  if (CurrentlyFocusedElement && prevSelected != CurrentlyFocusedElement) {
    Audio::PlayInGroup(Audio::ACG_SE, "sysse", 1, false, 0);
  }
}

SystemMenu::SystemMenu() : CommonMenu(FadeAnimation) {
  CommonMenu::Init();

  ItemsFade.Direction = AnimationDirection::In;
  ItemsFade.LoopMode = AnimationLoopMode::Stop;
  const auto& systemMenuProfile = Profile::CCLCC::SystemMenu::Get();
  ItemsFade.DurationIn = systemMenuProfile.ItemsFadeInDuration;
  ItemsFade.DurationOut = systemMenuProfile.ItemsFadeOutDuration;

  auto onClick = [this](auto* btn) { return MenuButtonOnClick(btn); };

  MainItems = new Widgets::Group(this);

  const RectF viewport = Window->GetViewport();
  ScreenCap.Sheet = SpriteSheet(viewport.Width, viewport.Height);
  Texture tex;
  tex.LoadSolidColor(static_cast<int>(viewport.Width),
                     static_cast<int>(viewport.Height), 0x000000);
  ScreenCap.Sheet.Texture = tex.Submit();
  ScreenCap.Bounds.SetSize(viewport.GetSize());

  const auto& systemMenu = Profile::SystemMenu::Get();
  for (int i = 0; i < systemMenu.MenuEntriesNum; i++) {
    SysMenuButton* menuButton =
        new SysMenuButton(i, systemMenu.MenuEntriesSprites[i], Sprite(),
                          systemMenu.MenuEntriesHSprites[i],
                          systemMenuProfile.MenuEntriesPositions[i],
                          systemMenuProfile.MenuEntriesButtonBounds[i]);

    menuButton->OnClickHandler = onClick;
    MainItems->Add(menuButton, FDIR_DOWN);
  }
  MainItems->Children[0]->SetFocus(
      MainItems->Children[systemMenu.MenuEntriesNum - 1], FDIR_UP);
  MainItems->Children[systemMenu.MenuEntriesNum - 1]->SetFocus(
      MainItems->Children[0], FDIR_DOWN);
}
void SystemMenu::Show() {
  if (State != Shown) {
    OpenedAsDirect = GetFlag(SF_SYSTEMMENUDIRECT);
    CommonMenu::OnShow(Profile::SystemMenu::Get().FadeInDuration,
                       Profile::SystemMenu::Get().FadeOutDuration,
                       FadeAnimation);

    if (State != Showing) FadeAnimation.StartIn();

    // If the function was called due to a submenu opening directly,
    // then don't take over focus
    if (!((ScrWork[SW_SYSMENUCT] == 32 && ScrWork[SW_SYSSUBMENUCT]) ||
          ScrWork[SW_CLRALPHA])) {
      if (UI::FocusedMenu != 0) {
        LastFocusedMenu = UI::FocusedMenu;
        LastFocusedMenu->IsFocused = false;
      }
      IsFocused = true;
      UI::FocusedMenu = this;
      if (State != Showing) ItemsFade.StartIn();
      MainItems->Show();
      if (LastFocusedButtonId &&
          *LastFocusedButtonId < Profile::SystemMenu::Get().MenuEntriesNum) {
        CurrentlyFocusedElement = MainItems->Children[*LastFocusedButtonId];
        CurrentlyFocusedElement->HasFocus = true;
      } else if (!CurrentlyFocusedElement) {
        AdvanceFocus(FDIR_DOWN);
      }
    }
    State = Showing;
  }
}

void SystemMenu::Hide() {
  if (State != Hidden) {
    if (CurrentlyFocusedElement) {
      auto* btn = static_cast<Widgets::Button*>(CurrentlyFocusedElement);
      if (btn) {
        LastFocusedButtonId = btn->Id;
      }
    }
    if (State != Hiding) {
      FadeAnimation.StartOut();
      ItemsFade.StartOut();
    }
    State = Hiding;
    if (LastFocusedMenu != 0) {
      UI::FocusedMenu = LastFocusedMenu;
      LastFocusedMenu->IsFocused = true;
    } else {
      UI::FocusedMenu = 0;
    }
    IsFocused = false;
  }
}

void SystemMenu::Update(float dt) {
  CommonMenu::Update(dt);
  UpdateInput(dt);

  if (State != Hidden && State != Hiding &&
      (GetFlag(SF_TITLEMODE) ||
       (LastSysMenuCt > ScrWork[SW_SYSMENUCT] && ScrWork[SW_SYSMENUCT] < 32) ||
       ScrWork[SW_SYSMENUALPHA] == 0)) {
    Hide();
  } else if (State != Shown && State != Showing && !GetFlag(SF_TITLEMODE) &&
             ((LastSysMenuCt < ScrWork[SW_SYSMENUCT] &&
               ScrWork[SW_SYSMENUCT] > 0))) {
    Show();
  }

  if (State == Showing && ScrWork[SW_SYSMENUCT] == 32) {
    State = Shown;
  } else if (State == Hiding && FadeAnimation.IsOut() && ItemsFade.IsOut() &&
             ScrWork[SW_SYSMENUCT] == 0) {
    State = Hidden;
    MainItems->Hide();
  }
  LastSysMenuCt = ScrWork[SW_SYSMENUCT];

  if (State != Hidden) {
    FadeAnimation.Update(dt);
    if (ItemsFade.IsIn() && ScrWork[SW_SYSSUBMENUCT] > 0 && State == Shown &&
        ItemsFadeComplete) {
      ItemsFade.StartOut();
      ItemsFadeComplete = false;
    } else if (ItemsFade.IsOut() && ScrWork[SW_SYSSUBMENUCT] < 32 &&
               State == Shown && ItemsFadeComplete) {
      ItemsFade.StartIn();
      ItemsFadeComplete = false;
    }
    ItemsFade.Update(dt);
    if (!ItemsFadeComplete) {
      if (ItemsFade.IsIn() && ScrWork[SW_SYSSUBMENUCT] == 0) {
        ItemsFadeComplete = true;
      } else if (ItemsFade.IsOut() && ScrWork[SW_SYSSUBMENUCT] == 32) {
        ItemsFadeComplete = true;
      }
    }

    const float itemsMoveProgress =
        glm::smoothstep(0.0f, 1.0f, 2.0f - 2.0f * ItemsFade.Progress) *
        (ScrWork[SW_SYSSUBMENUCT] > 0 ? 1.0f : -1.0f);
    MainItems->MoveTo(
        {Profile::CCLCC::SystemMenu::Get().MenuEntriesFadeXOffset *
             itemsMoveProgress,
         0.0f});

    bool savesDisabled = GetFlag(SF_SAVEDISABLE);
    bool noFreeSlots = SaveSystem::MaxSaveEntries ==
                       SaveSystem::Implementation->GetLockedQuickSaveCount();
    bool quickSaveLockState =
        savesDisabled || noFreeSlots || SaveSystem::HasQSavedOnCurrentLine();
    static_cast<UI::CCLCC::SysMenuButton*>(
        MainItems->Children[static_cast<size_t>(MenuItems::QuickSave)])
        ->IsLocked = quickSaveLockState;
    static_cast<UI::CCLCC::SysMenuButton*>(
        MainItems->Children[static_cast<size_t>(MenuItems::Save)])
        ->IsLocked = savesDisabled;
  }

  if (State == Shown && IsFocused) {
    MainItems->Update(dt);

    if ((CurrentInputDevice == Device::Mouse ||
         CurrentInputDevice == Device::Touch) &&
        ((PADinputMouseWentDown & PAD1A))) {
      bool noButtonsHovered = true;
      for (auto child : MainItems->Children) {
        auto button = static_cast<UI::CCLCC::SysMenuButton*>(child);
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

void SystemMenu::Render() {
  if (State != Hidden && !GetFlag(SF_TITLEMODE)) {
    glm::vec3 tint = {1.0f, 1.0f, 1.0f};
    if (!OpenedAsDirect) {
      CommonMenu::DrawBgSprite<true>(State, FadeAnimation, ScreenCap);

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
      if (currentActiveMenu == nullptr || currentActiveMenu->State == Hidden) {
        const float overlayAlpha =
            std::min(ScrWork[SW_SYSMENUCT] / 32.0f, 1.0f);
        CommonMenu::DrawOverlay(overlayAlpha);
      }
    }

    MainItems->Tint = glm::vec4(
        tint, glm::smoothstep(0.0f, 1.0f, 2.0f * ItemsFade.Progress - 1.0f));
    MainItems->Render();
  }
}

void SystemMenu::Init() {
  BGPosition = {
      CALCrnd((int)Profile::CCLCC::SystemMenu::Get().BGRandPosRange.x),
      CALCrnd((int)Profile::CCLCC::SystemMenu::Get().BGRandPosRange.y)};
  SetFlag(SF_SYSTEMMENUCAPTURE, true);

  CommonMenu::InitSmokePos();

  bool backlogLockState =
      GetFlag(SF_BACKLOG_NOLOG) || GetFlag(SF_MESREVDISABLE);
  static_cast<SysMenuButton*>(
      MainItems->Children[static_cast<size_t>(MenuItems::Backlog)])
      ->IsLocked = backlogLockState;

  // this flag needs to be recalculated after loading a game
  bool noFreeSlots = SaveSystem::MaxSaveEntries ==
                     SaveSystem::Implementation->GetLockedQuickSaveCount();
  SetFlag(SF_SAVEALLPROTECTED, noFreeSlots);
}

}  // namespace CCLCC
}  // namespace UI
}  // namespace Impacto