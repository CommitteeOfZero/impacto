#pragma once

#include "../../../spritesheet.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CC {
class DialogueBox : public ProfileBase<DialogueBox, ProfileId::CC> {
 public:
  void ConfigureImpl();

  Sprite ADVBoxMask;

  float ADVBoxEffectDuration{};

  std::vector<Sprite> NametagMainSprites;
  std::vector<Sprite> NametagLabelSprites;

  glm::vec2 NametagMainPos = glm::vec2(0.0f);
  glm::vec2 NametagLabelPos = glm::vec2(0.0f);

  float NametagShowDuration = 0.0f;
};
}  // namespace CC
}  // namespace Profile
}  // namespace Impacto