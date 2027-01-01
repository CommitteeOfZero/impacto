#pragma once

#include "../../../spritesheet.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace MO6TW {
class DialogueBox : public ProfileBase<DialogueBox, ProfileId::MO6TW> {
 public:
  void ConfigureImpl();

  Sprite ADVBoxPartLeft;
  Sprite ADVBoxPartRight;
  Sprite ADVBoxDecoration;

  glm::vec2 ADVBoxPartLeftPos{};
  glm::vec2 ADVBoxPartRightPos{};
  glm::vec2 ADVBoxDecorationPos{};
};
}  // namespace MO6TW
}  // namespace Profile
}  // namespace Impacto