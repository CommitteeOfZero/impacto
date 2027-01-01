#pragma once

#include "../../../spritesheet.h"
#include "../../../ui/buttonprompt.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CC {
class BacklogMenu : public ProfileBase<BacklogMenu, ProfileId::CC> {
 public:
  void ConfigureImpl();

  Sprite BacklogHeaderSprite;
  glm::vec2 BacklogHeaderPosition{};

  UI::ButtonPrompt BacklogControlsSprite;
  glm::vec2 BacklogControlsPosition{};

  SpriteSheet BacklogMaskSheet;

  float FadeInDirectDuration{};
  float FadeOutDirectDuration{};
};
}  // namespace CC
}  // namespace Profile
}  // namespace Impacto