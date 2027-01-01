#include "savemenu.h"

#include "../../profile/ui/savemenu.h"
#include "../../profile/games/mo8/savemenu.h"
#include "../../renderer/renderer.h"
#include "../../mem.h"
#include "../../profile/scriptvars.h"
#include "../../inputsystem.h"
#include "../../ui/widgets/button.h"
#include "../../data/savesystem.h"
#include "../../vm/interface/input.h"
#include "../../vm/vm.h"

namespace Impacto {
namespace UI {
namespace MO8 {

using namespace Impacto::Profile::ScriptVars;
using namespace Impacto::Vm::Interface;

using namespace Impacto::UI::Widgets;

Widget* EntryGrid[Profile::MO8::SaveMenu::RowsPerPage]
                 [Profile::MO8::SaveMenu::EntriesPerRow];

void SaveMenu::MenuButtonOnClick(Widgets::Button* target) {
  target->Hovered = false;
  if ((SaveSystem::GetSaveStatus(SaveSystem::SaveType::Full, target->Id) !=
       0) ||
      ScrWork[SW_SYSSUBMENUNO] == 4) {
    ScrWork[SW_SAVEFILENO] = target->Id;
  }
}

SaveMenu::SaveMenu() : UI::SaveMenu() {
  FadeAnimation.Direction = AnimationDirection::In;
  FadeAnimation.LoopMode = AnimationLoopMode::Stop;
  FadeAnimation.DurationIn = Profile::SaveMenu::Get().FadeInDuration;
  FadeAnimation.DurationOut = Profile::SaveMenu::Get().FadeOutDuration;

  PageControls = new Group(this);
  PageControls->FocusLock = false;
  Sprite nullSprite = Sprite();
  nullSprite.Bounds = RectF(0.0f, 0.0f, 0.0f, 0.0f);
  const auto& saveMenu = Profile::MO8::SaveMenu::Get();
  auto nextPage = new Button(0, saveMenu.NextButtonSprite,
                             saveMenu.NextButtonHighlightedSprite, nullSprite,
                             saveMenu.NextButtonPosition);
  auto previousPage = new Button(0, saveMenu.BackButtonSprite,
                                 saveMenu.BackButtonHighlightedSprite,
                                 nullSprite, saveMenu.BackButtonPosition);
  PageControls->Add(nextPage);
  PageControls->Add(previousPage);
  PageControls->VisibilityState = Shown;
}

void SaveMenu::Show() {
  if (State != Shown) {
    State = Showing;
    FadeAnimation.StartIn();
    if (UI::FocusedMenu != 0) {
      LastFocusedMenu = UI::FocusedMenu;
      LastFocusedMenu->IsFocused = false;
    }
    IsFocused = true;
    UI::FocusedMenu = this;
  }
}

void SaveMenu::Hide() {
  if (State != Hidden) {
    State = Hiding;
    FadeAnimation.StartOut();
    if (LastFocusedMenu != 0) {
      UI::FocusedMenu = LastFocusedMenu;
      LastFocusedMenu->IsFocused = true;
    } else {
      UI::FocusedMenu = 0;
    }
    IsFocused = false;
  }
}

void SaveMenu::Update(float dt) {
  UpdateInput(dt);

  FadeAnimation.Update(dt);
  bool subMenuSave = ScrWork[SW_SYSSUBMENUNO] == 0 ||
                     ScrWork[SW_SYSSUBMENUNO] == 3 ||
                     ScrWork[SW_SYSSUBMENUNO] == 4;
  if (ScrWork[SW_SYSSUBMENUCT] < 16 && subMenuSave && State == Shown) {
    Hide();
  } else if (ScrWork[SW_SYSSUBMENUCT] > 0 && subMenuSave && State == Hidden) {
    Show();
  }

  if (ScrWork[SW_SYSSUBMENUCT] == 16 && subMenuSave && FadeAnimation.IsIn())
    State = Shown;
  else if (ScrWork[SW_SYSSUBMENUCT] == 0 && subMenuSave &&
           FadeAnimation.IsOut())
    State = Hidden;

  if (State == Shown) {
    PageControls->Update(dt);
    PageControls->UpdateInput(dt);
    if (GetControlState(ControlType::Back)) {
      SetFlag(SF_SUBMENUEXIT, true);
    }
  }
}

void SaveMenu::Render() {
  if (State == Hidden) return;

  glm::vec4 col(1.0f, 1.0f, 1.0f, FadeAnimation.Progress);
  const auto& saveMenu = Profile::MO8::SaveMenu::Get();
  Renderer->DrawSprite(saveMenu.SaveMenuBackgroundSprite, glm::vec2(0.0f), col);
  switch (ScrWork[SW_SYSSUBMENUNO]) {
    case 0:
      Renderer->DrawSprite(saveMenu.QuickLoadTextSprite,
                           saveMenu.MenuTitleTextPos, col);
      break;
    case 3:
      Renderer->DrawSprite(saveMenu.SaveTextSprite, saveMenu.MenuTitleTextPos,
                           col);
      break;
    case 4:
      Renderer->DrawSprite(saveMenu.LoadTextSprite, saveMenu.MenuTitleTextPos,
                           col);
      break;
  }
  PageControls->Tint = col;
  PageControls->Render();
}

}  // namespace MO8
}  // namespace UI
}  // namespace Impacto