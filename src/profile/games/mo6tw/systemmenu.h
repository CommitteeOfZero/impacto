#pragma once

#include "../../../spritesheet.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace MO6TW {
class SystemMenu : public ProfileBase<SystemMenu, ProfileId::MO6TW> {
 public:
  void ConfigureImpl();

  Sprite SystemMenuBackgroundSprite;
  Sprite MenuEntriesHighlightedSprite;

  float MenuEntriesTargetWidth{};
  float SystemMenuX{};
  float SystemMenuY{};
};
}  // namespace MO6TW
}  // namespace Profile
}  // namespace Impacto