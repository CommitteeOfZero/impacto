#pragma once

#include "../../../spritesheet.h"
#include "../../../ui/buttonprompt.h"
#include "../../../games/cclcc/commonmenu.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CCLCC {
class SystemMenu : public ProfileBase<SystemMenu, ProfileId::CCLCC> {
 public:
  static constexpr int MenuEntriesNumMax = 16;

  Sprite SystemMenuBG;
  Sprite SystemMenuFrame;
  float ItemsFadeInDuration{};
  float ItemsFadeOutDuration{};
  float FadeInDirectDuration{};
  float FadeOutDirectDuration{};

  Sprite OverlaySprite;

  glm::vec2 MenuEntriesPositions[MenuEntriesNumMax]{};
  RectF MenuEntriesButtonBounds[MenuEntriesNumMax];
  float MenuEntriesFadeXOffset{};

  UI::ButtonPrompt MenuButtonGuide;
  glm::vec2 MenuButtonGuidePos{};
  float MenuButtonGuideFadeXOffset{};

  glm::vec2 BGDispOffsetTopLeft{};
  glm::vec2 BGDispOffsetBottomLeft{};
  glm::vec2 BGDispOffsetTopRight{};
  glm::vec2 BGDispOffsetBottomRight{};

  glm::vec2 FrameOffsetTopLeft{};
  glm::vec2 FrameOffsetBottomLeft{};
  glm::vec2 FrameOffsetTopRight{};
  glm::vec2 FrameOffsetBottomRight{};

  glm::vec3 AngleMultiplier{};
  glm::vec2 BGRandPosRange{};

  glm::vec2 BGTranslationOffset{};

  float SmokeOpacityNormal{};
  float SmokeOpacitySystemMenu{};
  glm::vec2 SmokePosition{};
  std::array<Sprite, UI::CCLCC::SmokeLayerCount> SmokeSprites;
  std::array<float, UI::CCLCC::SmokeLayerCount> SmokeAnimationDurations{};

  void ConfigureImpl();
};
}  // namespace CCLCC
}  // namespace Profile
}  // namespace Impacto