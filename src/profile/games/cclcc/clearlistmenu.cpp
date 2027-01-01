#include "clearlistmenu.h"
#include "../../profile_internal.h"
#include "../../../ui/ui.h"
#include "../../../games/cclcc/clearlistmenu.h"
#include "../../../game.h"

namespace Impacto {
namespace Profile {
namespace CCLCC {

void ClearListMenu::ConfigureImpl() {
  ClearListBookLayerSprite =
      EnsureGetMember<Sprite>("ClearListBookLayerSprite");
  ClearListGuideSprite =
      EnsureGetMember<UI::ButtonPrompt>("ClearListGuideSprite");
  ClearListMaskSprite = EnsureGetMember<Sprite>("ClearListMaskSprite");

  GetMemberArray<Sprite>(std::span(EndingSprites, Endings), "EndingSprites");
  EndingSpriteOffsetY = EnsureGetMember<float>("EndingSpriteOffsetY");
  MenuOffsetY = EnsureGetMember<float>("MenuOffsetY");

  FadeInDuration = EnsureGetMember<float>("FadeInDuration");
  FadeOutDuration = EnsureGetMember<float>("FadeOutDuration");

  ClearListGuidePosition = EnsureGetMember<glm::vec2>("ClearListGuidePosition");

  auto drawType = EnsureGetMember<Game::DrawComponentType>("DrawType");

  UI::ClearListMenuPtr = new UI::CCLCC::ClearListMenu();
  UI::Menus[drawType].push_back(UI::ClearListMenuPtr);
}

}  // namespace CCLCC
}  // namespace Profile
}  // namespace Impacto