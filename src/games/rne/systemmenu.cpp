#include "systemmenu.h"

#include "../../profile/ui/systemmenu.h"
#include "../../profile/games/rne/systemmenu.h"
#include "../../games/rne/tilebackground.h"
#include "../../renderer/renderer.h"
#include "../../mem.h"
#include "../../profile/scriptvars.h"
#include "../../inputsystem.h"
#include "../../ui/widgets/button.h"
#include "../../ui/widgets/rne/sysmenubutton.h"

namespace Impacto {
namespace UI {
namespace RNE {

using namespace Impacto::Profile::ScriptVars;

using namespace Impacto::UI::Widgets;
using namespace Impacto::UI::Widgets::RNE;

void SystemMenu::MenuButtonOnClick(Widgets::Button* target) {
  target->Hovered = false;
  ScrWork[SW_SYSMENUCNO] = target->Id;
  ChoiceMade = true;
}

SystemMenu::SystemMenu() {
  MainItems = new Widgets::Group(this);

  auto onClick = [this](auto* btn) { return MenuButtonOnClick(btn); };

  Sprite nullSprite = Sprite();
  nullSprite.Bounds = RectF(0.0f, 0.0f, 0.0f, 0.0f);

  const auto& systemMenu = Profile::SystemMenu::Get();
  for (int i = 0; i < systemMenu.MenuEntriesNum; i++) {
    SysMenuButton* menuButton =
        new SysMenuButton(i, systemMenu.MenuEntriesSprites[i], nullSprite,
                          systemMenu.MenuEntriesHSprites[i],
                          glm::vec2(*systemMenu.MenuEntriesX,
                                    *systemMenu.MenuEntriesFirstY +
                                        (*systemMenu.MenuEntriesYPadding * i)));

    menuButton->OnClickHandler = onClick;
    MainItems->Add(menuButton, FDIR_DOWN);
  }
}

void SystemMenu::Show() {
  if (State != Shown) {
    State = Showing;
    if (BackgroundAnimation) BackgroundAnimation->StartIn();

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
    HighlightAnimation.StartOut();
    for (auto& item : MainItems->Children) {
      item->HasFocus = false;
    }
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

  if (ScrWork[SW_SYSMENUALPHA] < 256 && State == Shown) {
    Hide();
  }

  if (ScrWork[SW_SYSMENUCT] == 100 && State == Shown) {
    Hide();
  }

  SkyMoveAnimation.Update(dt);
  EntriesMoveAnimation.Update(dt);
  HighlightAnimation.Update(dt);
  if (BackgroundAnimation) BackgroundAnimation->Update(dt);

  const auto& systemMenu = Profile::RNE::SystemMenu::Get();
  if (State == Showing) {
    if (BackgroundAnimation->Progress >= systemMenu.SkyInStartProgress) {
      if (SkyMoveAnimation.IsOut()) SkyMoveAnimation.StartIn();
      if (EntriesMoveAnimation.IsOut()) EntriesMoveAnimation.StartIn();
    }
    if (SkyMoveAnimation.IsIn()) {
      if (HighlightAnimation.IsOut()) HighlightAnimation.StartIn();
    }
    if (HighlightAnimation.IsIn()) State = Shown;
  } else if (State == Hiding) {
    if (HighlightAnimation.IsOut()) {
      if (BackgroundAnimation && BackgroundAnimation->IsIn())
        BackgroundAnimation->StartOut();
    }
    if (BackgroundAnimation->Progress <= systemMenu.SkyOutStartProgress) {
      if (SkyMoveAnimation.IsIn()) SkyMoveAnimation.StartOut();
      if (EntriesMoveAnimation.IsIn()) EntriesMoveAnimation.StartOut();
    }
    if (BackgroundAnimation->IsOut()) State = Hidden;
  }

  int idx = 0;
  for (auto& item : MainItems->Children) {
    item->MoveTo(
        glm::vec2(((idx * systemMenu.MenuEntriesXSkew) +
                   *Profile::SystemMenu::Get().MenuEntriesXOffset) *
                      (1.0f - EntriesMoveAnimation.Progress),
                  *Profile::SystemMenu::Get().MenuEntriesFirstY +
                      (*Profile::SystemMenu::Get().MenuEntriesYPadding * idx)));
    item->Tint.a = glm::smoothstep(
        0.0f, 1.0f, 1.0f - (idx + 1) * (1.0f - EntriesMoveAnimation.Progress));
    Button* button = (Button*)item;
    button->HighlightSprite.Bounds.Width =
        systemMenu.MenuEntriesTargetWidth * HighlightAnimation.Progress;
    idx++;
  }

  if (ScrWork[SW_SYSMENUALPHA] == 0) {
    MainItems->Hide();
  }

  if (State == Shown && IsFocused) {
    MainItems->Update(dt);
    MainItems->UpdateInput(dt);
  }
}

void SystemMenu::Render() {
  if (State != Hidden && ScrWork[SW_SYSMENUALPHA] > 0) {
    if (BackgroundAnimation) BackgroundAnimation->Render();
    glm::vec4 colSky(1.0f);
    colSky.a = glm::smoothstep(0.0f, 1.0f, SkyMoveAnimation.Progress);

    const auto& systemMenu = Profile::RNE::SystemMenu::Get();
    glm::vec2 destSky =
        glm::vec2(systemMenu.SkyBackgroundBeginX +
                      (SkyMoveAnimation.Progress *
                       std::abs(systemMenu.SkyBackgroundBeginX)),
                  systemMenu.SkyBackgroundY);
    Renderer->DrawSprite(systemMenu.SkyBackgroundSprite, destSky, colSky);
    Renderer->DrawSprite(systemMenu.SkyArrowSprite, destSky, colSky);

    Renderer->DrawSprite(
        systemMenu.SkyTextSprite,
        glm::vec2(systemMenu.SkyTextBeginX +
                      (SkyMoveAnimation.Progress *
                       std::abs(systemMenu.SkyBackgroundBeginX)),
                  systemMenu.SkyTextY),
        colSky);

    Sprite buttonBackgroundSprite = systemMenu.ButtonBackgroundSprite;
    buttonBackgroundSprite.Bounds.X =
        systemMenu.ButtonBackgroundSprStartX -
        (systemMenu.ButtonBackgroundTargetWidth * SkyMoveAnimation.Progress);
    buttonBackgroundSprite.Bounds.Width =
        systemMenu.ButtonBackgroundTargetWidth * SkyMoveAnimation.Progress;
    Renderer->DrawSprite(buttonBackgroundSprite,
                         glm::vec2(systemMenu.ButtonBackgroundStartX -
                                       (systemMenu.ButtonBackgroundStartX *
                                        SkyMoveAnimation.Progress),
                                   systemMenu.ButtonBackgroundY),
                         glm::vec4(1.0f));

    if (SkyMoveAnimation.IsIn()) {
      UI::DrawButtonPrompt(
          systemMenu.ButtonPromptsSprite,
          glm::vec2(systemMenu.ButtonBackgroundX, systemMenu.ButtonBackgroundY),
          glm::vec4(1.0f));
    }
    MainItems->Render();
  }
}

}  // namespace RNE
}  // namespace UI
}  // namespace Impacto
