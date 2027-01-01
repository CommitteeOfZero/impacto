#pragma once

#include "../../../spritesheet.h"
#include "../../../ui/buttonprompt.h"
#include "../../../spriteanimation.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CCLCC {
class OptionsMenu : public ProfileBase<OptionsMenu, ProfileId::CCLCC> {
 public:
  static int constexpr PageCount = 4;
  static int constexpr PagePanelSpriteCount = PageCount * 2;
  static int constexpr LabelCount = 13;
  static int constexpr NametagCount = 13;
  static int constexpr PortraitCount = NametagCount * 2;

  Sprite BackgroundSprite;
  glm::vec2 BackgroundPosition{};
  glm::vec2 BackgroundFadeStartPosition{};

  glm::vec3 HighlightColor{};

  Sprite PointerSprite;
  glm::vec2 PointerOffset{};

  Sprite HeaderSprite;
  glm::vec2 HeaderPosition{};
  Sprite PageHeaderSprites[PageCount];
  glm::vec2 PageHeaderPosition{};

  Sprite PagePanelSprite;
  glm::vec2 PagePanelPosition{};
  glm::vec2 PagePanelFadeStartPosition{};
  Sprite PagePanelSprites[PagePanelSpriteCount];
  glm::vec2 PagePanelIconOffsets[PagePanelSpriteCount]{};
  SpriteAnimationDef PoleAnimation;
  RectF PagePanelHoverBounds[PageCount];

  Sprite SliderTrackSprite;
  glm::vec2 SliderTrackOffset{};
  Sprite VoiceSliderTrackSprite;
  glm::vec2 VoiceSliderOffset{};
  Sprite BinaryBoxSprite;
  glm::vec2 BinaryBoxOffset{};
  float SliderSpeed{};

  Sprite SkipReadSprite;
  Sprite SkipAllSprite;
  Sprite OnSprite;
  Sprite OffSprite;
  Sprite YesSprite;
  Sprite NoSprite;

  UI::ButtonPrompt GuideSprite;
  UI::ButtonPrompt VoiceGuideSprite;
  glm::vec2 GuidePosition{};
  glm::vec2 GuideFadeStartPosition{};

  glm::vec2 EntriesStartPosition{};
  int EntriesVerticalOffset{};
  glm::vec2 SoundEntriesStartPosition{};
  int SoundEntriesVerticalOffset{};
  glm::vec2 VoiceEntriesOffset{};
  glm::vec2 EntryDimensions{};
  glm::vec2 VoiceEntryDimensions{};

  Sprite LabelSprites[LabelCount];
  glm::vec2 LabelOffset{};
  Sprite NametagSprites[NametagCount];
  glm::vec2 NametagOffset{};
  Sprite PortraitSprites[PortraitCount];
  glm::vec2 PortraitOffset{};
  glm::vec2 VoicePosition{};

  void ConfigureImpl();
};
}  // namespace CCLCC
}  // namespace Profile
}  // namespace Impacto