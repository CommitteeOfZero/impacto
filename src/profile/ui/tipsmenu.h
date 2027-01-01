#pragma once

#include "../../ui/ui.h"
#include "../../spritesheet.h"
#include "../profilebase.h"

namespace Impacto {
namespace Profile {
class TipsMenu : public ProfileBase<TipsMenu> {
 public:
  Impacto::UI::TipsMenuType Type = Impacto::UI::TipsMenuType::None;

  Sprite BackgroundSprite;

  float FadeInDuration{};
  float FadeOutDuration{};

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto