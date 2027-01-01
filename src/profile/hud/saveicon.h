#pragma once

#include "../../spriteanimation.h"
#include "../profilebase.h"

namespace Impacto {
namespace Profile {
class SaveIcon : public ProfileBase<SaveIcon> {
 public:
  static constexpr size_t CHLCC_SAVE_ICON_SPRITES = 3;

  enum class SaveIconType : int {
    Default,
    CHLCC,
  };
  SaveIconType SaveIconCurrentType = SaveIconType::Default;

  SpriteAnimationDef ForegroundAnimation;
  glm::vec2 DefaultPosition{};
  Sprite BackgroundSprite;
  glm::vec2 BackgroundOffset{};
  float BackgroundMaxAlpha{};
  uint8_t FullyVisibleSpriteIndex{};
  float FadeInDuration{};
  float FadeOutDuration{};
  bool SaveIconMenuOverlay = true;

  std::vector<Sprite> SaveIconSprites;
  float ActiveAnimationDuration{};

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto