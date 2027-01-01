#include "titlemenu.h"

#include "../../profile/ui/titlemenu.h"
#include "../../profile/games/rne/titlemenu.h"
#include "../../renderer/renderer.h"
#include "../../texture/texture.h"
#include "../../spritesheet.h"
#include "../../games/rne/tilebackground.h"
#include "../../audio/audiosystem.h"
#include "../../audio/audiostream.h"
#include "../../audio/audiochannel.h"
#include "../../io/vfs.h"
#include "../../mem.h"
#include "../../profile/scriptvars.h"
#include "../../background2d.h"

namespace Impacto {
namespace UI {
namespace RNE {

using namespace Impacto::Profile::ScriptVars;

static int constexpr TitleBgBufferId = 3;

TitleMenu::TitleMenu() {}

void TitleMenu::Show() {
  if (State == Hidden) {
    if (BackgroundAnimation) {
      Impacto::RNE::TileBackground* background =
          (Impacto::RNE::TileBackground*)BackgroundAnimation;
      Backgrounds2D[TitleBgBufferId]->BgSprite.BaseScale =
          glm::vec2(1280.0f / 960.0f, 720.0f / 544.0f);
      background->BackgroundSprite = Backgrounds2D[TitleBgBufferId]->BgSprite;
      BackgroundAnimation->StartIn();
    }
    State = Showing;
  }
}
void TitleMenu::Hide() {
  if (State == Shown) {
    if (BackgroundAnimation) BackgroundAnimation->StartOut();
    State = Hiding;
  }
}
void TitleMenu::Update(float dt) {
  UpdateInput(dt);

  if (BackgroundAnimation) BackgroundAnimation->Update(dt);
  PreTitleItemsAnimation.Update(dt);
  PressToStartAnimation.Update(dt);
  if (GetFlag(SF_TITLEMODE)) {
    Show();
  } else {
    Hide();
  }

  if (State == Showing) {
    if (BackgroundAnimation->IsIn()) {
      if (PreTitleItemsAnimation.IsOut()) PreTitleItemsAnimation.StartIn();
      if (PreTitleItemsAnimation.IsIn() &&
          PressToStartAnimation.State == AnimationState::Stopped)
        PressToStartAnimation.StartIn();
    }
    if (PreTitleItemsAnimation.IsIn()) State = Shown;
  } else if (State == Hiding) {
    if (BackgroundAnimation->IsOut()) State = Hidden;
  }
}
void TitleMenu::Render() {
  if (State != Hidden && GetFlag(SF_TITLEMODE)) {
    if (BackgroundAnimation) BackgroundAnimation->Render();
    if (BackgroundAnimation->IsIn()) {
      glm::vec4 col = glm::vec4(1.0f);
      col.a = glm::smoothstep(0.0f, 1.0f, PressToStartAnimation.Progress);
      Renderer->DrawSprite(Profile::TitleMenu::Get().PressToStartSprite,
                           Profile::TitleMenu::Get().PressToStartPos, col);

      const auto& titleMenu = Profile::RNE::TitleMenu::Get();
      Sprite lineSprite = titleMenu.LineSprite;
      lineSprite.Bounds.Width =
          titleMenu.LineWidth * PreTitleItemsAnimation.Progress;
      Sprite copyrightSprite = titleMenu.CopyrightSprite;
      copyrightSprite.Bounds.Width =
          titleMenu.CopyrightWidth * PreTitleItemsAnimation.Progress;
      Sprite eliteSprite = titleMenu.EliteSprite;
      eliteSprite.Bounds.Height =
          titleMenu.EliteHeight * PreTitleItemsAnimation.Progress;
      Sprite logoSprite = titleMenu.LogoSprite;
      logoSprite.Bounds.Width =
          titleMenu.LogoWidth * PreTitleItemsAnimation.Progress;

      Renderer->DrawSprite(lineSprite,
                           glm::vec2(titleMenu.LineX, titleMenu.LineY),
                           glm::vec4(1.0f));
      Renderer->DrawSprite(
          copyrightSprite,
          glm::vec2(titleMenu.CopyrightX, titleMenu.CopyrightY),
          glm::vec4(1.0f));
      Renderer->DrawSprite(eliteSprite,
                           glm::vec2(titleMenu.EliteX, titleMenu.EliteY),
                           glm::vec4(1.0f));
      Renderer->DrawSprite(logoSprite, {titleMenu.LogoX, titleMenu.LogoY},
                           glm::vec4(1.0f), ScrWork[SW_TITLECGNO] == 542);
    }
  }
}

}  // namespace RNE
}  // namespace UI
}  // namespace Impacto