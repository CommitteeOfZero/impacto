#include "systemmenu.h"

#include "../../profile/ui/systemmenu.h"
#include "../../profile/games/mo8/systemmenu.h"
#include "../../renderer/renderer.h"
#include "../../mem.h"
#include "../../profile/scriptvars.h"
#include "../../inputsystem.h"
#include "../../ui/widgets/button.h"
#include "../../audio/audiosystem.h"

namespace Impacto {
namespace UI {
namespace MO8 {

using namespace Impacto::Profile::ScriptVars;

using namespace Impacto::UI::Widgets;

void SystemMenu::MenuButtonOnClick(Widgets::Button* target) {
  target->Hovered = false;
  ScrWork[SW_SYSMENUCNO] = target->Id;
  ChoiceMade = true;
  // When exiting through a menu button remove focus from the menu to avoid
  // triggering the onClick handler again
  if (target->Id == Profile::MO8::SystemMenu::Get().ExitMenuButtonId)
    IsFocused = false;
  else
    Audio::PlayInGroup(Audio::ACG_SE, "sysse", 5, false, 0.0f);
}

SystemMenu::SystemMenu() {
  MainItems = new Widgets::Group(this);

  auto onClick = [this](auto* btn) { return MenuButtonOnClick(btn); };

  Sprite nullSprite = Sprite();
  nullSprite.Bounds = RectF(0.0f, 0.0f, 0.0f, 0.0f);

  const auto& systemMenu = Profile::SystemMenu::Get();
  for (int i = 0; i < systemMenu.MenuEntriesNum; i++) {
    Button* menuButton =
        new Button(i, systemMenu.MenuEntriesSprites[i],
                   systemMenu.MenuEntriesHSprites[i], nullSprite,
                   glm::vec2(*systemMenu.MenuEntriesX,
                             *systemMenu.MenuEntriesFirstY +
                                 (*systemMenu.MenuEntriesYPadding * i)));
    menuButton->LockedSprite =
        Profile::MO8::SystemMenu::Get().MenuEntriesLSprites[i];

    menuButton->OnClickHandler = onClick;
    MainItems->Add(menuButton, FDIR_DOWN);
  }

  FadeAnimation.Direction = AnimationDirection::In;
  FadeAnimation.LoopMode = AnimationLoopMode::Stop;
  FadeAnimation.DurationIn = systemMenu.FadeInDuration;
  FadeAnimation.DurationOut = systemMenu.FadeOutDuration;
}

void SystemMenu::Show() {
  if (State != Shown) {
    State = Showing;
    FadeAnimation.StartIn();
    MainItems->Show();
    if (UI::FocusedMenu != 0) {
      LastFocusedMenu = UI::FocusedMenu;
      LastFocusedMenu->IsFocused = false;
    }
    IsFocused = true;
    UI::FocusedMenu = this;

    if (LastFocusedButtonId &&
        *LastFocusedButtonId < Profile::SystemMenu::Get().MenuEntriesNum) {
      CurrentlyFocusedElement = MainItems->Children[*LastFocusedButtonId];
      CurrentlyFocusedElement->HasFocus = true;
    }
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

    State = Hiding;
    FadeAnimation.StartOut();
    MainItems->Hide();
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
  UpdateInput(dt);

  FadeAnimation.Update(dt);
  if (ScrWork[SW_SYSMENUCT] < 32 && State == Shown) {
    Hide();
  }

  if (ScrWork[SW_SYSMENUCT] == 32 && FadeAnimation.IsIn())
    State = Shown;
  else if (ScrWork[SW_SYSMENUCT] == 0 && FadeAnimation.IsOut())
    State = Hidden;

  if (State == Shown && IsFocused) {
    MainItems->Update(dt);
    MainItems->UpdateInput(dt);
  }
}

void SystemMenu::Render() {
  if (State != Hidden && ScrWork[SW_SYSMENUALPHA] > 0) {
    glm::vec4 col(1.0f, 1.0f, 1.0f, FadeAnimation.Progress);
    Renderer->DrawSprite(
        Profile::MO8::SystemMenu::Get().SystemMenuBackgroundSprite,
        glm::vec2(Profile::MO8::SystemMenu::Get().SystemMenuX,
                  Profile::MO8::SystemMenu::Get().SystemMenuY),
        col);
    MainItems->Tint = col;
    MainItems->Render();
  }
}

}  // namespace MO8
}  // namespace UI
}  // namespace Impacto