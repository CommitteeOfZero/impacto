#pragma once

#include <optional>
#include "../../ui/ui.h"
#include "../../spritesheet.h"
#include "../profilebase.h"

namespace Impacto {
namespace Profile {
class SystemMenu : public ProfileBase<SystemMenu> {
 public:
  Impacto::UI::SystemMenuType Type = Impacto::UI::SystemMenuType::None;

  static int constexpr MenuEntriesNumMax = 16;

  Sprite MenuEntriesSprites[MenuEntriesNumMax];
  Sprite MenuEntriesHSprites[MenuEntriesNumMax];
  int MenuEntriesNum{};
  int MenuEntriesHNum{};
  std::optional<float> MenuEntriesX;
  std::optional<float> MenuEntriesXOffset;
  std::optional<float> MenuEntriesFirstY;
  std::optional<float> MenuEntriesYPadding;
  float FadeInDuration = 0.5f;
  float FadeOutDuration = 0.5f;

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto