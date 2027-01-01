#pragma once
#include "../../../spritesheet.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CCLCC {
class MapSystem : public ProfileBase<MapSystem, ProfileId::CCLCC> {
 public:
  static constexpr int MapPartsPhotoSpritesNumMax = 32;
  static constexpr int MapPartsArticleSpritesNumMax = 16;
  static constexpr int MapPartsPinSpritesNumMax = 12;
  static constexpr int MapPartsTagSpritesNumMax = 16;

  Sprite MapBgSprite;
  Sprite MapPartsPhotoSprites[MapPartsPhotoSpritesNumMax];
  Sprite MapPartsArticleSprites[MapPartsArticleSpritesNumMax];
  Sprite MapPartsPinSprites[MapPartsPinSpritesNumMax];
  Sprite MapPartsTagSprites[MapPartsTagSpritesNumMax];
  Sprite SelectedMapPoolTagSprite;
  Sprite MapLine;
  Sprite MapLineRed;

  float FadeAnimationDuration{};

  void ConfigureImpl();
};
}  // namespace CCLCC
}  // namespace Profile
}  // namespace Impacto