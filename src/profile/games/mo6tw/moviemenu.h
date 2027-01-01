#pragma once

#include "../../../spritesheet.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace MO6TW {
class MovieMenu : public ProfileBase<MovieMenu, ProfileId::MO6TW> {
 public:
  void ConfigureImpl();

  static int constexpr MaxMovieThumbnails = 10;

  Sprite BackgroundSprite;

  Sprite FirstOPTopPartSprite;
  Sprite FirstOPBottomPartSprite;
  Sprite SecondOPTopPartSprite;
  Sprite SecondOPBottomPartSprite;
  Sprite UnlockedMovieThumbnailSprites[MaxMovieThumbnails];
  Sprite LockedMovieThumbnailSprites[MaxMovieThumbnails];
  Sprite SelectionHighlightTopLeft;
  Sprite SelectionHighlightTopRight;
  Sprite SelectionHighlightBottomLeft;
  Sprite SelectionHighlightBottomRight;
  int ItemCount{};
  int ItemsPerRow{};
  glm::vec2 InitialItemPosition{};
  glm::vec2 ItemOffset{};

  float HighlightAnimationDuration{};
  glm::vec2 HighlightTopLeftOffset{};
  glm::vec2 HighlightTopRightOffset{};
  glm::vec2 HighlightBottomLeftOffset{};
  glm::vec2 HighlightBottomRightOffset{};

  float FadeInDuration{};
  float FadeOutDuration{};
};
}  // namespace MO6TW
}  // namespace Profile
}  // namespace Impacto