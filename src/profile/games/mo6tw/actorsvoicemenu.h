#pragma once

#include "../../../spritesheet.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace MO6TW {
class ActorsVoiceMenu : public ProfileBase<ActorsVoiceMenu, ProfileId::MO6TW> {
 public:
  static int constexpr ActorsVoiceCount = 8;

  void ConfigureImpl();

  Sprite BackgroundSprite;

  Sprite UnlockedSprites[ActorsVoiceCount];
  Sprite LockedSprites[ActorsVoiceCount];
  Sprite UnlockedHighlightedSprites[ActorsVoiceCount];
  Sprite LockedHighlightedSprites[ActorsVoiceCount];
  glm::vec2 InitialItemPosition{};
  glm::vec2 ItemOffset{};
  int CharacterBackgroundBufferId{};

  float FadeInDuration{};
  float FadeOutDuration{};
};
}  // namespace MO6TW
}  // namespace Profile
}  // namespace Impacto