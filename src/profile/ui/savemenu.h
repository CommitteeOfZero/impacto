#pragma once

#include "../../ui/ui.h"
#include "../../spritesheet.h"
#include "../profilebase.h"

namespace Impacto {
namespace Profile {
class SaveMenu : public ProfileBase<SaveMenu> {
 public:
  Impacto::UI::SaveMenuType Type = Impacto::UI::SaveMenuType::None;

  Sprite EmptyThumbnailSprite;

  float FadeInDuration{};
  float FadeOutDuration{};

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto