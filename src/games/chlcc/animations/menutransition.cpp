#include "menutransition.h"

#include "../../../profile/game.h"
#include "../../../profile/games/chlcc/commonmenu.h"

namespace Impacto {
namespace UI {
namespace CHLCC {

MenuTransitionAnimation::MenuTransitionAnimation() {
  SetDuration(Profile::CHLCC::CommonMenu::Get().MenuTransitionDuration);
}

glm::vec2 MenuTransitionAnimation::GetPageOffset() const {
  glm::vec2 position = {0.0f, 0.0f};

  if (IsIn()) return position;

  const auto& commonMenu = Profile::CHLCC::CommonMenu::Get();
  const float startProgress =
      commonMenu.ShowPageAnimationStartTime / commonMenu.MenuTransitionDuration;
  const float endProgress =
      startProgress +
      commonMenu.ShowPageAnimationDuration / commonMenu.MenuTransitionDuration;

  if (startProgress < Progress && Progress < endProgress) {
    const float progress =
        (Progress - startProgress) / (endProgress - startProgress);
    const float angle = progress * std::numbers::pi_v<float> * 0.5f;

    position = {0.0f,
                (std::sin(angle) - 1.0f) * Profile::Game::Get().DesignHeight};

  } else if (Progress <= startProgress) {
    position = {0.0f, -Profile::Game::Get().DesignHeight};
  }
  return position;
}

}  // namespace CHLCC
}  // namespace UI
}  // namespace Impacto