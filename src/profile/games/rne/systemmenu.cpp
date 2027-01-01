#include "systemmenu.h"
#include "../../profile_internal.h"
#include "tilebackground.h"

#include "../../ui/systemmenu.h"
#include "../../../ui/ui.h"
#include "../../../games/rne/systemmenu.h"
#include "../../../game.h"

namespace Impacto {
namespace Profile {
namespace RNE {

void SystemMenu::ConfigureImpl() {
  EnsurePushMemberOfType("Background", LUA_TTABLE);
  Animation* backgroundAnimation = RNE::ParseTileBackground();
  RNE::ParseTileBackground();
  Pop();

  SkyBackgroundSprite = EnsureGetMember<Sprite>("SkyBackgroundSprite");
  SkyArrowSprite = EnsureGetMember<Sprite>("SkyArrowSprite");
  SkyTextSprite = EnsureGetMember<Sprite>("SkyTextSprite");
  SkyBackgroundBeginX = EnsureGetMember<float>("SkyBackgroundBeginX");
  SkyBackgroundY = EnsureGetMember<float>("SkyBackgroundY");
  SkyTextBeginX = EnsureGetMember<float>("SkyTextBeginX");
  SkyTextY = EnsureGetMember<float>("SkyTextY");
  MenuEntriesXSkew = EnsureGetMember<float>("MenuEntriesXSkew");
  MenuEntriesTargetWidth = EnsureGetMember<float>("MenuEntriesTargetWidth");
  SkyInStartProgress = EnsureGetMember<float>("SkyInStartProgress");
  SkyOutStartProgress = EnsureGetMember<float>("SkyOutStartProgress");
  SkyMoveDurationIn = EnsureGetMember<float>("SkyMoveDurationIn");
  SkyMoveDurationOut = EnsureGetMember<float>("SkyMoveDurationOut");
  EntriesMoveDurationIn = EnsureGetMember<float>("EntriesMoveDurationIn");
  EntriesMoveDurationOut = EnsureGetMember<float>("EntriesMoveDurationOut");
  HighlightDurationIn = EnsureGetMember<float>("HighlightDurationIn");
  HighlightDurationOut = EnsureGetMember<float>("HighlightDurationOut");

  ButtonBackgroundSprite = EnsureGetMember<Sprite>("ButtonBackgroundSprite");
  ButtonPromptsSprite =
      EnsureGetMember<UI::ButtonPrompt>("ButtonPromptsSprite");
  ButtonBackgroundStartX = EnsureGetMember<float>("ButtonBackgroundStartX");
  ButtonBackgroundX = EnsureGetMember<float>("ButtonBackgroundX");
  ButtonBackgroundY = EnsureGetMember<float>("ButtonBackgroundY");
  ButtonBackgroundTargetWidth =
      EnsureGetMember<float>("ButtonBackgroundTargetWidth");
  ButtonBackgroundSprStartX =
      EnsureGetMember<float>("ButtonBackgroundSprStartX");

  auto drawType = EnsureGetMember<Game::DrawComponentType>("DrawType");

  UI::RNE::SystemMenu* menu = new UI::RNE::SystemMenu();
  menu->BackgroundAnimation = backgroundAnimation;
  menu->SkyMoveAnimation.DurationIn = SkyMoveDurationIn;
  menu->SkyMoveAnimation.DurationOut = SkyMoveDurationOut;
  menu->EntriesMoveAnimation.DurationIn = EntriesMoveDurationIn;
  menu->EntriesMoveAnimation.DurationOut = EntriesMoveDurationOut;
  menu->HighlightAnimation.DurationIn = HighlightDurationIn;
  menu->HighlightAnimation.DurationOut = HighlightDurationOut;
  UI::SystemMenuPtr = menu;
  UI::Menus[drawType].push_back(UI::SystemMenuPtr);
}

}  // namespace RNE
}  // namespace Profile
}  // namespace Impacto