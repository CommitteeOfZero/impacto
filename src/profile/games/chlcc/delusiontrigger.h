#pragma once

#include "../../../spritesheet.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CHLCC {
class DelusionTrigger : public ProfileBase<DelusionTrigger, ProfileId::CHLCC> {
 public:
  Sprite BackgroundSprite;
  Sprite BackgroundSpriteMask;
  Sprite ScreenMask;
  Sprite LeftDelusionHeartSprite;
  Sprite RightDelusionHeartSprite;
  glm::vec2 LeftDelusionHeartPos{};
  glm::vec2 RightDelusionHeartPos{};
  float DelusionHeartPulseDuration{};
  float DelusionHeartPulseScale{};
  std::array<std::vector<Sprite>, 21> DelusionTextGlyphs;
  float DelusionTextXVelocity{};
  float DelusionTextFadeDuration{};
  float DelusionScaledGlyphWidth{};
  float DelusionScaledGlyphHeight{};
  float DelusionTextLineSpacing{};

  void ConfigureImpl();
};
}  // namespace CHLCC
}  // namespace Profile
}  // namespace Impacto
