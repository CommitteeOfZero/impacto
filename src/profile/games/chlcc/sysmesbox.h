#pragma once

#include "../../../spritesheet.h"
#include "../../../games/chlcc/sysmesbox.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CHLCC {
class SysMesBox : public ProfileBase<SysMesBox, ProfileId::CHLCC> {
 public:
  void ConfigureImpl();

  Sprite Box;
  Sprite BoxDecoration;
  Sprite SelectionLeftPart;
  Sprite SelectionRightPart;
  Sprite SelectionMiddlePart;
  Sprite LoadingStar;

  float BoxX{};
  float BoxY{};
  float ChoicePadding{};
  float ChoiceY{};
  float ChoiceXBase{};
  float MinMaxMesWidth{};
  float MinHighlightWidth{};
  float HighlightBaseWidth{};
  float HighlightRightPartSpriteWidth{};
  float HighlightYOffset{};
  float HighlightXOffset{};
  float HighlightXBase{};
  float HighlightXStep{};
  float LoadingStarsFadeDuration{};
  glm::vec2 LoadingStarsPosition{};
};
}  // namespace CHLCC
}  // namespace Profile
}  // namespace Impacto