#pragma once

#include "../../../spritesheet.h"
#include "../../../ui/buttonprompt.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CCLCC {
class ClearListMenu : public ProfileBase<ClearListMenu, ProfileId::CCLCC> {
 public:
  static int constexpr Endings = 10;

  Sprite ClearListBookLayerSprite;
  Sprite ClearListCompleteBookLayerSprite;
  UI::ButtonPrompt ClearListGuideSprite;
  Sprite ClearListMaskSprite;

  Sprite EndingSprites[Endings];
  float EndingSpriteOffsetY{};
  float MenuOffsetY{};

  float FadeInDuration{};
  float FadeOutDuration{};
  glm::vec2 ClearListGuidePosition{};

  void ConfigureImpl();
};
}  // namespace CCLCC
}  // namespace Profile
}  // namespace Impacto