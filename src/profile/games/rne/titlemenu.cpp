#include "titlemenu.h"
#include "../../profile_internal.h"
#include "tilebackground.h"

#include "../../ui/titlemenu.h"
#include "../../../game.h"
#include "../../../ui/ui.h"
#include "../../../games/rne/titlemenu.h"

namespace Impacto {
namespace Profile {
namespace RNE {

void TitleMenu::ConfigureImpl() {
  EnsurePushMemberOfType("Background", LUA_TTABLE);
  Animation* backgroundAnimation = RNE::ParseTileBackground();
  Pop();

  LineSprite = EnsureGetMember<Sprite>("LineSprite");
  CopyrightSprite = EnsureGetMember<Sprite>("CopyrightSprite");
  EliteSprite = EnsureGetMember<Sprite>("EliteSprite");
  LogoSprite = EnsureGetMember<Sprite>("LogoSprite");

  LineWidth = EnsureGetMember<float>("LineWidth");
  CopyrightWidth = EnsureGetMember<float>("CopyrightWidth");
  EliteHeight = EnsureGetMember<float>("EliteHeight");
  LogoWidth = EnsureGetMember<float>("LogoWidth");
  LineX = EnsureGetMember<float>("LineX");
  LineY = EnsureGetMember<float>("LineY");
  CopyrightX = EnsureGetMember<float>("CopyrightX");
  CopyrightY = EnsureGetMember<float>("CopyrightY");
  EliteX = EnsureGetMember<float>("EliteX");
  EliteY = EnsureGetMember<float>("EliteY");
  LogoX = EnsureGetMember<float>("LogoX");
  LogoY = EnsureGetMember<float>("LogoY");

  PreTitleAnimDurationIn = EnsureGetMember<float>("PreTitleAnimDurationIn");
  PreTitleAnimDurationOut = EnsureGetMember<float>("PreTitleAnimDurationOut");

  auto drawType = EnsureGetMember<Game::DrawComponentType>("DrawType");

  UI::RNE::TitleMenu* menu = new UI::RNE::TitleMenu();
  menu->BackgroundAnimation = backgroundAnimation;
  menu->PressToStartAnimation.DurationIn =
      Profile::TitleMenu::Get().PressToStartAnimDurationIn;
  menu->PressToStartAnimation.DurationOut =
      Profile::TitleMenu::Get().PressToStartAnimDurationOut;
  menu->PressToStartAnimation.LoopMode = AnimationLoopMode::ReverseDirection;
  menu->PreTitleItemsAnimation.DurationIn = PreTitleAnimDurationIn;
  menu->PreTitleItemsAnimation.DurationOut = PreTitleAnimDurationOut;
  UI::TitleMenuPtr = menu;
  UI::Menus[drawType].push_back(UI::TitleMenuPtr);
}

}  // namespace RNE
}  // namespace Profile
}  // namespace Impacto