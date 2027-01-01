#include "backlogmenu.h"

#include "../../profile/games/chlcc/backlogmenu.h"
#include "../../profile/games/chlcc/commonmenu.h"
#include "../../profile/ui/backlogmenu.h"
#include "../../ui/widgets/chlcc/backlogentry.h"
#include "../../profile/scriptvars.h"
#include "../../profile/profile_internal.h"
#include "../../renderer/renderer.h"
#include "../../audio/audiosystem.h"

namespace Impacto {
namespace UI {
namespace CHLCC {

using namespace Impacto::Profile::CHLCC::CommonMenu;
using namespace Impacto::UI::Widgets::CHLCC;
using namespace Impacto::Profile::ScriptVars;

BacklogMenu::BacklogMenu() : CommonMenu(true) {}

void BacklogMenu::Show() {
  if (State != Shown) {
    if (State != Showing) {
      MenuTransition.StartIn();
      FromSystemMenuTransition->StartIn();
    }
    IsFocused = true;
    UI::BacklogMenu<BacklogEntry>::Show();
  }
}

void BacklogMenu::Hide() {
  if (State != Hidden) {
    if (State != Hiding) {
      MenuTransition.StartOut();
      FromSystemMenuTransition->StartOut();
    }
    State = Hiding;
    if (LastFocusedMenu != 0) {
      UI::FocusedMenu = LastFocusedMenu;
      LastFocusedMenu->IsFocused = true;
    } else {
      UI::FocusedMenu = 0;
    }
    IsFocused = false;
    Audio::Channels[Audio::AC_REV]->Stop(0.0f);
  }
}

void BacklogMenu::Render() {
  if (State == Hidden) return;
  const auto& backlogMenu = Profile::CHLCC::BacklogMenu::Get();
  CommonMenu::DrawSubmenu(backlogMenu.BackgroundColor, backlogMenu.CircleSprite,
                          backlogMenu.MenuTitleText,
                          backlogMenu.MenuTitleTextAngle);

  if (MenuTransition.Progress < 0.22f) return;

  float yOffset = 0;

  yOffset = MenuTransition.GetPageOffset().y;
  const auto& backlogMenuProfile = Profile::BacklogMenu::Get();
  Renderer->DrawSprite(backlogMenuProfile.BacklogBackground,
                       {0.0f, 0.0f + yOffset});
  CommonMenu::DrawButtonPrompt(backlogMenu.ButtonPromptSprite,
                               backlogMenu.ButtonPromptPosition);

  if (MenuTransition.Progress > 0.34f) {
    Renderer->EnableScissor();
    Renderer->SetScissorRect(backlogMenuProfile.BacklogBackground.Bounds);
    Renderer->DrawSprite(backlogMenu.MenuTitleText, LeftTitlePos);
    Renderer->DisableScissor();
    RenderHighlight({0.0f, yOffset});
  }

  Renderer->EnableScissor();
  Renderer->SetScissorRect(
      RectF(backlogMenuProfile.RenderingBounds).Translate({0.0f, yOffset}));
  for (auto& entry : Entries) {
    if (!entry.Bounds.Intersects(backlogMenuProfile.RenderingBounds)) continue;

    entry.Move({0.0f, yOffset});
    entry.Render();
    entry.Move({0.0f, -yOffset});
  }
  Renderer->DisableScissor();

  MainScrollbar.Move({0.0f, yOffset});
  MainScrollbar.Render();
  MainScrollbar.Move({0.0f, -yOffset});
}

void BacklogMenu::Update(float dt) {
  const int sysMenuCt = ScrWork[SW_SYSMENUCT];
  const int systemMenuCHG = ScrWork[SW_SYSTEMMENUCHG];

  if (ShouldHide(SF_BACKLOGMENU, State, true)) {
    Hide();
  } else if (ShouldShow(SF_BACKLOGMENU, State)) {
    Show();
  }

  if (MenuTransition.IsOut() && !GetFlag(SF_BACKLOGMENU) &&
      systemMenuCHG == 0 && (sysMenuCt == 0 || GetFlag(SF_SYSTEMMENU)) &&
      State == Hiding) {
    State = Hidden;

    for (auto& entry : Entries) {
      entry.Hide();
    }
  } else if (MenuTransition.IsIn() && sysMenuCt == 10000 &&
             (systemMenuCHG == 0 || systemMenuCHG == 64) &&
             GetFlag(SF_BACKLOGMENU) && State == Showing) {
    State = Shown;
  }

  if (State != Hidden) {
    UI::BacklogMenu<BacklogEntry>::Update(dt);
    MenuTransition.Update(dt);
    FromSystemMenuTransition->Update(dt);
    if (MenuTransition.Direction == AnimationDirection::Out &&
        MenuTransition.Progress <= 0.72f) {
      TitleFade.StartOut();
    } else if (MenuTransition.IsIn() &&
               (TitleFade.Direction == AnimationDirection::In ||
                TitleFade.IsOut())) {
      TitleFade.StartIn();
    }
    TitleFade.Update(dt);
    UpdateTitles(Profile::CHLCC::BacklogMenu::Get().MenuTitleTextRightPosition,
                 Profile::CHLCC::BacklogMenu::Get().MenuTitleTextLeftPosition,
                 false);
  }
}
}  // namespace CHLCC
}  // namespace UI
}  // namespace Impacto
