#pragma once

#include "../../ui/ui.h"
#include "../../spritesheet.h"
#include "../profilebase.h"

namespace Impacto {
namespace Profile {
class TitleMenu : public ProfileBase<TitleMenu> {
 public:
  static int constexpr MenuEntriesNumMax = 32;

  Impacto::UI::TitleMenuType Type = Impacto::UI::TitleMenuType::None;

  Sprite PressToStartSprite;
  Sprite MenuEntriesSprites[MenuEntriesNumMax];
  Sprite MenuEntriesHSprites[MenuEntriesNumMax];

  int MenuEntriesNum{};

  float PressToStartAnimDurationIn{};
  float PressToStartAnimDurationOut{};

  glm::vec2 PressToStartPos{};

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto