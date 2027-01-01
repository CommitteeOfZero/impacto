#pragma once

#include "../../../spritesheet.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace MO6TW {
class TitleMenu : public ProfileBase<TitleMenu, ProfileId::MO6TW> {
 public:
  void ConfigureImpl();

  Sprite BackgroundSprite;
  Sprite CopyrightSprite;
  Sprite LogoSprite;
  Sprite MenuBackgroundSprite;
  Sprite MenuItemLockedSprite;
  Sprite MenuItemLockedSpriteH;

  float MenuEntriesX{};
  float MenuEntriesFirstY{};
  float MenuEntriesYPadding{};
  float MenuEntriesTargetWidth{};
  float LogoX{};
  float LogoY{};
  float CopyrightX{};
  float CopyrightY{};
  float PrimaryFadeAnimDuration{};
  glm::vec2 SecondaryMenuAnimTarget{};
  float SecondaryMenuPadding{};
  float SecondaryMenuAnimDuration{};
  float SecondaryMenuAnimUnderX{};
  float ExtraStoryItemCount{};
  float ContinueItemCount{};
  float MemoriesItemCount{};
  float SystemItemCount{};
};
}  // namespace MO6TW
}  // namespace Profile
}  // namespace Impacto