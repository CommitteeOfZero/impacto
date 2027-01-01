#pragma once

#include "../../spriteanimation.h"
#include "../profilebase.h"

namespace Impacto {
namespace Profile {
class LoadingDisplay : public ProfileBase<LoadingDisplay> {
 public:
  SpriteAnimationDef ResourceLoadBgAnim;
  SpriteAnimationDef SaveLoadBgAnim;
  SpriteAnimationDef LoadingIconAnim;
  SpriteAnimationDef LoadingTextAnim;

  glm::vec2 ResourceBgPos{};
  glm::vec2 SaveBgPos{};
  glm::vec2 IconPos{};
  glm::vec2 TextPos{};

  float FadeInDuration{};
  float FadeOutDuration{};

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto