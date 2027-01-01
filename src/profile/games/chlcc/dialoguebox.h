#pragma once

#include "../../../spritesheet.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CHLCC {
class DialogueBox : public ProfileBase<DialogueBox, ProfileId::CHLCC> {
 public:
  void ConfigureImpl();

  Sprite SecondaryADVBoxSprite;
  Sprite SecondaryNametagSprite;

  Sprite ErinBoxSprite;
  glm::vec2 ErinBoxPos{};
};
}  // namespace CHLCC
}  // namespace Profile
}  // namespace Impacto