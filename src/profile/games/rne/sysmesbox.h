#pragma once

#include "../../../spritesheet.h"
#include "../../../games/rne/sysmesbox.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace RNE {
class SysMesBox : public ProfileBase<SysMesBox, ProfileId::RNE> {
 public:
  void ConfigureImpl();

  Sprite BoxDecorationTop;
  Sprite BoxDecorationBottom;
  Sprite TextDecoration;
  Sprite MessageLabel;
  Sprite Line1;
  Sprite Line2;
  Sprite ButtonYes;
  Sprite ButtonNo;
  Sprite ButtonOK;
  Sprite ButtonYesHighlighted;
  Sprite ButtonNoHighlighted;
  Sprite ButtonOKHighlighted;

  float LinePositionXFirst{};
  float LinePositionX{};
  float LinePositionMultiplier{};
  float LineWidthFirst{};
  float LineWidthBase{};
  float LineWidthMultiplier{};
  float Line1SpriteY{};
  float Line2SpriteY{};
  float LineSpriteHeight{};
  float LineDisplayXBase{};
  float Line1DisplayY{};
  float Line2DisplayY{};
  float BoxDisplayStartCount{};
  float BoxHeightBase{};
  float BoxHeightMultiplier{};
  float BoxWidth{};
  float BoxTextFontSize{};
  float BoxTopYBase{};
  float BoxDisplayX{};
  float MessageLabelSpriteXBase{};
  float MessageLabelSpriteY{};
  float MessageLabelSpriteHeight{};
  float MessageLabelSpriteMultiplier{};
  float ButtonYesDisplayXBase{};
  float ButtonRightDisplayXBase{};
  float ButtonWidth{};
  float ButtonSelectedSpriteY{};
  float ButtonYOffset{};
  float ButtonYWidthBase{};
  float ButtonRightWidthBase{};
  float TextDecorationStart{};
  float TextDecorationTopYOffset{};
  float TextDecorationBottomYOffset{};
};
}  // namespace RNE
}  // namespace Profile
}  // namespace Impacto