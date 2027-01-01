#pragma once

#include "../../../spritesheet.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace MO8 {
class SystemMenu : public ProfileBase<SystemMenu, ProfileId::MO8> {
 public:
  void ConfigureImpl();

  static int constexpr MenuEntriesNumMax = 16;

  Sprite SystemMenuBackgroundSprite;
  Sprite MenuEntriesLSprites[MenuEntriesNumMax];
  int MenuEntriesLNum{};

  int ExitMenuButtonId{};

  float MenuEntriesTargetWidth{};
  float SystemMenuX{};
  float SystemMenuY{};
};
}  // namespace MO8
}  // namespace Profile
}  // namespace Impacto