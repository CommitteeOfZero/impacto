#include "backlogmenu.h"

#include "../../profile/game.h"
#include "../../ui/backlogmenu.h"
#include "../../ui/widgets/cc/backlogentry.h"
#include "../../profile/ui/backlogmenu.h"
#include "../../profile/games/cc/backlogmenu.h"
#include "../../profile/scriptvars.h"
#include "../../audio/audiosystem.h"

#include "../cclcc/systemmenu.h"

namespace Impacto {
namespace UI {
namespace CC {

using namespace Impacto::UI::Widgets::CC;
using namespace Impacto::Profile::ScriptVars;

void BacklogMenu::MenuButtonOnClick(Widgets::BacklogEntry* target) {
  UI::BacklogMenu<BacklogEntry>::MenuButtonOnClick(target);

  if (!target->AudioId.has_value())
    Audio::PlayInGroup(Audio::ACG_SE, "sysse", 4, false, 0.0f);
}

void BacklogMenu::Show() {
  CommonMenu::OnShow(Profile::BacklogMenu::Get().FadeInDuration,
                     Profile::BacklogMenu::Get().FadeOutDuration,
                     FadeAnimation);
  UI::BacklogMenu<BacklogEntry>::Show();
}

void BacklogMenu::Hide() {
  Audio::Channels[Audio::AC_REV]->Stop(0.0f);
  UI::BacklogMenu<BacklogEntry>::Hide();
}

void BacklogMenu::UpdateVisibility() {
  if (LastSubMenuCt > ScrWork[SW_SYSSUBMENUCT] &&
      ScrWork[SW_SYSSUBMENUCT] < 32 && State != Hidden && State != Hiding) {
    Hide();
  } else if (LastSubMenuCt < ScrWork[SW_SYSSUBMENUCT] &&
             ScrWork[SW_SYSSUBMENUCT] > 0 && ScrWork[SW_SYSSUBMENUNO] == 1 &&
             State != Shown && State != Showing) {
    Show();
  }

  if (FadeAnimation.IsIn() && ScrWork[SW_SYSSUBMENUCT] == 32) {
    State = Shown;
    IsFocused = true;
  } else if (State == Hiding && FadeAnimation.IsOut() &&
             ScrWork[SW_SYSSUBMENUCT] == 0) {
    State = Hidden;
    IsFocused = false;
    if (UI::FocusedMenu) UI::FocusedMenu->IsFocused = true;

    for (auto& entry : Entries) {
      entry.Hide();
    }
  }
  LastSubMenuCt = ScrWork[SW_SYSSUBMENUCT];
}

void BacklogMenu::Update(float dt) {
  float prevScrollPos = *MainScrollbar.Value;
  UI::BacklogMenu<BacklogEntry>::Update(dt);
  if (IsFocused && prevScrollPos != *MainScrollbar.Value) {
    if (auto* menu = dynamic_cast<UI::CCLCC::SystemMenu*>(UI::SystemMenuPtr)) {
      menu->BGPosition.y += (prevScrollPos - *MainScrollbar.Value) * 0.5f;
    }
  }
}

void BacklogMenu::Render() {
  if (State == Hidden) return;

  const float opacity = glm::smoothstep(0.0f, 1.0f, FadeAnimation.Progress);
  const glm::vec4 transition(1.0f, 1.0f, 1.0f, opacity);

  const auto& backlogMenuProfile = Profile::BacklogMenu::Get();
  const float backgroundY = static_cast<float>(
      fmod(PageY, backlogMenuProfile.BacklogBackground.Bounds.Height));

  if (OpenedAsDirect) CommonMenu::DrawBgSprite<false>(State, FadeAnimation);

  for (float yPos = backgroundY - Profile::Game::Get().DesignHeight;
       yPos <= Profile::Game::Get().DesignHeight;
       yPos += backlogMenuProfile.BacklogBackground.Bounds.Height) {
    Renderer->DrawSprite(backlogMenuProfile.BacklogBackground, {0.0f, yPos},
                         transition);
  }

  RenderHighlight();
  const auto& backlogMenu = Profile::CC::BacklogMenu::Get();
  Renderer->DrawSprite(backlogMenu.BacklogHeaderSprite,
                       backlogMenu.BacklogHeaderPosition, transition);

  for (auto& entry : Entries) {
    if (!entry.Bounds.Intersects(backlogMenuProfile.RenderingBounds)) continue;
    entry.Tint = transition;
    entry.Render();
  }

  MainScrollbar.Tint = transition;
  MainScrollbar.Render();

  if (ScrWork[SW_SYSSUBMENUNO] == 1) {
    CommonMenu::DrawOverlay(OpenedAsDirect ? opacity : 1.0f);
    if (GetFlag(SF_TITLEMODE)) {
      CommonMenu::DrawSmoke(Profile::CCLCC::SystemMenu::SmokeOpacityNormal *
                            (1.0f - FadeAnimation.Progress));
    }
  }

  UI::DrawButtonPrompt(backlogMenu.BacklogControlsSprite,
                       backlogMenu.BacklogControlsPosition, transition);
}

}  // namespace CC
}  // namespace UI
}  // namespace Impacto