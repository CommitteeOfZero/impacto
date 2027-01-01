#include "titlemenu.h"
#include "../../profile_internal.h"

#include "../../ui/titlemenu.h"
#include "../../../game.h"
#include "../../../ui/ui.h"
#include "../../../games/dash/titlemenu.h"

namespace Impacto {
namespace Profile {
namespace Dash {

void TitleMenu::ConfigureImpl() {
  BackgroundSprite = EnsureGetMember<Sprite>("BackgroundSprite");

  auto drawType = EnsureGetMember<Game::DrawComponentType>("DrawType");

  UI::Dash::TitleMenu* menu = new UI::Dash::TitleMenu();
  menu->PressToStartAnimation.DurationIn =
      Profile::TitleMenu::Get().PressToStartAnimDurationIn;
  menu->PressToStartAnimation.DurationOut =
      Profile::TitleMenu::Get().PressToStartAnimDurationOut;
  menu->PressToStartAnimation.LoopMode = AnimationLoopMode::ReverseDirection;
  UI::TitleMenuPtr = menu;
  UI::Menus[drawType].push_back(UI::TitleMenuPtr);
}

}  // namespace Dash
}  // namespace Profile
}  // namespace Impacto