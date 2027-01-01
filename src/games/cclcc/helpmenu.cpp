#include "helpmenu.h"

#include "../../profile/games/cclcc/helpmenu.h"
#include "../../profile/games/cclcc/systemmenu.h"
#include "../../profile/ui/backlogmenu.h"
#include "../../profile/overlay/helpmenu.h"
#include "../../profile/dialogue.h"
#include "../../renderer/renderer.h"
#include "../../mem.h"
#include "../../profile/scriptvars.h"
#include "../../vm/interface/input.h"
#include "../../profile/game.h"
#include "../../inputsystem.h"
#include "../../audio/audiosystem.h"
#include "../../overlay/overlay.h"

namespace Impacto {
namespace UI {
namespace CCLCC {

using namespace Impacto::Profile::ScriptVars;

using namespace Impacto::Vm::Interface;

using namespace Impacto::UI::Widgets;

static void SignalSubmenuExit() {
  SetFlag(SF_SUBMENUEXIT, 1);
  SetFlag(SF_MANUALLOAD_COMPLETE, 0);
  SetFlag(SF_MANUALLOAD_END, 1);
}

HelpMenu::HelpMenu() : CommonMenu(FadeAnimation) {
  NextPageAnimation.DurationIn =
      Profile::CCLCC::HelpMenu::Get().NextPageInDuration;
  NextPageAnimation.DurationOut =
      Profile::CCLCC::HelpMenu::Get().NextPageOutDuration;
}

void HelpMenu::Show() {
  if (State != Showing) {
    State = Showing;
    CommonMenu::OnShow(Profile::CCLCC::HelpMenu::Get().FadeInDuration,
                       Profile::CCLCC::HelpMenu::Get().FadeOutDuration,
                       FadeAnimation);

    if (UI::FocusedMenu != 0) {
      LastFocusedMenu = UI::FocusedMenu;
      LastFocusedMenu->IsFocused = false;
    }
    UI::FocusedMenu = this;

    FadeAnimation.StartIn();
    NextPageAnimation.StartIn();
  }
}

void HelpMenu::Hide() {
  if (State != Hiding) {
    State = Hiding;
    FadeAnimation.StartOut(true);
    NextPageAnimation.StartOut();
    Audio::PlayInGroup(Audio::ACG_SE, "sysse", 3, false, 0);
    if (LastFocusedMenu != 0) {
      UI::FocusedMenu = LastFocusedMenu;
    } else {
      UI::FocusedMenu = 0;
    }
  }
}

void HelpMenu::Update(float dt) {
  if (ScrWork[SW_SYSSUBMENUCT] < 32 && State == Shown) {
    Hide();
  } else if (ScrWork[SW_SYSSUBMENUCT] > 0 && State == Hidden &&
             (ScrWork[SW_SYSSUBMENUNO] == 11)) {
    if (Profile::Overlay::HelpMenu::Get().UseOverlayHelp) {
      SignalSubmenuExit();
      State = Shown;
      Overlay::OverlayShown = true;
      Overlay::RequestedTab = Overlay::OverlayTab::Help;
    } else {
      Show();
    }
  }

  if (State != Hidden) {
    FadeAnimation.Update(dt);
    NextPageAnimation.Update(dt);
  }

  if (State == Shown && ScrWork[SW_SYSSUBMENUNO] == 11) {
    UpdateInput(dt);
  }

  if (State == Showing && FadeAnimation.Progress == 1.0f &&
      ScrWork[SW_SYSSUBMENUCT] == 32) {
    State = Shown;
    IsFocused = true;
  } else if (State == Hiding && FadeAnimation.Progress == 0.0f &&
             ScrWork[SW_SYSSUBMENUCT] == 0) {
    State = Hidden;
    IsFocused = false;
    if (UI::FocusedMenu) UI::FocusedMenu->IsFocused = true;
  }
}

void HelpMenu::UpdateInput(float dt) {
  bool backBtnPressed =
      (PADinputButtonWentDown | PADinputMouseWentDown) & PAD1B;
  if (State == Shown && backBtnPressed) {
    PreviousPage = -1;
    SignalSubmenuExit();
  }

  auto manualPages = Profile::CCLCC::HelpMenu::Get().ManualPages.size();

  if (manualPages > 1) {
    bool prevBtnPressed =
        ((PADinputButtonWentDown | PADinputMouseWentDown) & PADcustom[38]) ||
        Input::MouseWheelDeltaY < 0 || Input::TouchFlickLeft;
    if (State == Shown && prevBtnPressed && FadeAnimation.Progress == 1.0f) {
      PreviousPage = CurrentPage;
      CurrentPage = (int)((CurrentPage - 1 + manualPages) % manualPages);
      FadeAnimation.StartIn(true);
      NextPageAnimation.StartIn(true);
      IsGoingNext = false;
    }

    bool nextBtnPressed =
        ((PADinputButtonWentDown | PADinputMouseWentDown) & PADcustom[39]) ||
        Input::MouseWheelDeltaY > 0 || Input::TouchFlickRight;
    if (State == Shown && nextBtnPressed && FadeAnimation.Progress == 1.0f) {
      PreviousPage = CurrentPage;
      CurrentPage = (CurrentPage + 1) % manualPages;
      FadeAnimation.StartIn(true);
      NextPageAnimation.StartIn(true);
      IsGoingNext = true;
    }
  }
}

void HelpMenu::Render() {
  if (State == Hidden) return;

  float transition = glm::smoothstep(0.0f, 1.0f, FadeAnimation.Progress);
  float topLeftX = 0.0f;

  if (OpenedAsDirect) CommonMenu::DrawBgSprite<false>(State, FadeAnimation);

  const auto& helpMenu = Profile::CCLCC::HelpMenu::Get();
  if (!helpMenu.ManualPages.empty()) {
    // If the help menu is managed by the overlay, there are 0 manual pages

    if (PreviousPage != -1) {
      Renderer->DrawSprite(helpMenu.ManualPages[PreviousPage],
                           glm::vec2(0.0f, 0.0f), glm::vec4{1.0f});

      transition = NextPageAnimation.Progress;
      topLeftX = IsGoingNext ? NextPageAnimation.Progress * 1920.0f - 1920.0f
                             : (1.0f - NextPageAnimation.Progress) * 1920.0f;
      Renderer->DrawSprite(helpMenu.ManualPages[CurrentPage],
                           glm::vec2(topLeftX, 0.0f),
                           glm::vec4{glm::vec3{1.0f}, transition});
    } else {
      topLeftX =
          (OpenedAsDirect ? 1.0f : transition) * 32 * 200 * 0.0625f - 400.0f;
      Renderer->DrawSprite(helpMenu.ManualPages[CurrentPage],
                           glm::vec2(topLeftX, 0.0f),
                           glm::vec4{glm::vec3{1.0f}, transition});
    }
  }

  if (ScrWork[SW_SYSSUBMENUNO] == 11) {
    CommonMenu::DrawOverlay();
    if (GetFlag(SF_TITLEMODE) && State != Shown) {
      CommonMenu::DrawSmoke(Profile::CCLCC::SystemMenu::SmokeOpacityNormal *
                            (1.0f - FadeAnimation.Progress));
    }
  }
}

}  // namespace CCLCC
}  // namespace UI
}  // namespace Impacto