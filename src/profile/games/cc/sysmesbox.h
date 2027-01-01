#pragma once

#include "../../../spritesheet.h"
#include "../../../games/mo6tw/sysmesbox.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CC {
class SysMesBox : public ProfileBase<SysMesBox, ProfileId::CC> {
 public:
  static int constexpr SealSpriteCount = 8;
  Sprite SumoSealSprites[SealSpriteCount];

  Sprite ButtonYes;
  Sprite ButtonNo;
  Sprite ButtonOK;
  Sprite ButtonYesHighlighted;
  Sprite ButtonNoHighlighted;
  Sprite ButtonOKHighlighted;

  float SumoSealCenterPosX[SealSpriteCount]{};
  float SumoSealCenterPosY[SealSpriteCount]{};
  float ButtonYesCenterPosX{};
  float ButtonYesCenterPosY{};
  float ButtonNoCenterPosX{};
  float ButtonNoCenterPosY{};
  float ButtonOKCenterPosX{};
  float ButtonOKCenterPosY{};
  float AnimationProgressWidgetsStartOffset{};
  float ButtonNoDisplayStart{};
  float ButtonNoAnimationProgressOffset{};
  float ButtonYesNoScaleMultiplier{};
  float ButtonOKScaleMultiplier{};
  float ButtonScaleMax{};
  float ButtonYesAnimationProgressEnd{};
  float ButtonYesNoAlphaDivider{};
  float WidgetsAlphaMultiplier{};

  RectF ButtonYesHoverBounds;
  RectF ButtonNoHoverBounds;
  RectF ButtonOkHoverBounds;

  void ConfigureImpl();
};
}  // namespace CC
}  // namespace Profile
}  // namespace Impacto