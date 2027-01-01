#pragma once

#include "../../../spritesheet.h"
#include "../../../ui/buttonprompt.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CHLCC {
class BacklogMenu : public ProfileBase<BacklogMenu, ProfileId::CHLCC> {
 public:
  void ConfigureImpl();

  uint32_t BackgroundColor{};
  Sprite CircleSprite;
  glm::vec2 MenuTitleTextRightPosition{};
  glm::vec2 MenuTitleTextLeftPosition{};
  float MenuTitleTextAngle{};
  Sprite MenuTitleText;

  glm::vec2 ButtonPromptPosition{};
  UI::ButtonPrompt ButtonPromptSprite;
};
}  // namespace CHLCC
}  // namespace Profile
}  // namespace Impacto