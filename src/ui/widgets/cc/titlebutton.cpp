#include "titlebutton.h"

#include "../../../renderer/renderer.h"
#include "../../../profile/games/cc/titlemenu.h"

namespace Impacto {
namespace UI {
namespace Widgets {
namespace CC {

void TitleButton::Render() {
  if (HasFocus) {
    if (!IsSubButton) {  // Main buttons
      const auto& titleMenu = Profile::CC::TitleMenu::Get();
      Renderer->DrawSprite(HighlightSprite,
                           glm::vec2(Bounds.X - titleMenu.ItemHighlightOffsetX,
                                     Bounds.Y - titleMenu.ItemHighlightOffsetY),
                           Tint);
      Renderer->DrawSprite(
          titleMenu.ItemHighlightPointerSprite,
          glm::vec2(Bounds.X - titleMenu.ItemHighlightPointerY, Bounds.Y),
          Tint);
      Renderer->DrawSprite(FocusedSprite, glm::vec2(Bounds.X, Bounds.Y), Tint);
    } else {  // Sub buttons
      Renderer->DrawSprite(HighlightSprite, glm::vec2(Bounds.X, Bounds.Y),
                           Tint);
      Renderer->DrawSprite(FocusedSprite, glm::vec2(Bounds.X, Bounds.Y), Tint);
    }
  } else {
    if (Enabled) {
      Renderer->DrawSprite(NormalSprite, glm::vec2(Bounds.X, Bounds.Y), Tint);
    } else {
      Renderer->DrawSprite(DisabledSprite, glm::vec2(Bounds.X, Bounds.Y), Tint);
    }
  }
}

}  // namespace CC
}  // namespace Widgets
}  // namespace UI
}  // namespace Impacto