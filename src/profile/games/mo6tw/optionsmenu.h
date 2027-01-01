#pragma once

#include "../../../spritesheet.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace MO6TW {
class OptionsMenu : public ProfileBase<OptionsMenu, ProfileId::MO6TW> {
 public:
  static int constexpr VoiceToggleCount = 14;
  static int constexpr SectionHeaderSpriteCount = 13 * 2;
  static int constexpr CheckboxLabelCount = 14;
  static int constexpr AutoSaveTriggerXPosCount = 4;

  Sprite BackgroundSprite;

  Sprite VoiceToggleEnabledSprites[VoiceToggleCount];
  Sprite VoiceToggleDisabledSprites[VoiceToggleCount];
  Sprite VoiceToggleHighlightSprite;

  glm::vec2 VoiceToggleStart{};
  glm::vec2 VoiceTogglePadding{};
  int VoiceTogglePerLine{};

  Sprite SectionHeaderSprites[SectionHeaderSpriteCount];

  Sprite SliderTrackSprite;
  Sprite SliderFillSprite;
  Sprite SliderThumbSprite;

  Sprite CheckboxBoxSprite;
  Sprite CheckboxTickSprite;
  Sprite CheckboxLabelSprites[CheckboxLabelCount];

  glm::vec2 FirstPageSliderPos{};
  float FirstPageSliderMargin{};
  glm::vec2 SliderThumbOffset{};
  glm::vec2 CheckboxLabelOffset{};
  glm::vec2 CheckboxFirstPos{};
  float CheckboxFirstSectionPaddingX{};
  glm::vec2 CheckboxMargin{};
  glm::vec2 CheckboxSecondPos{};
  float CheckboxSecondSectionFirstPaddingX{};
  float AutoSaveTriggerXPos[AutoSaveTriggerXPosCount]{};
  glm::vec2 ScreenSizeSliderPos{};
  glm::vec2 TipsPos{};
  glm::vec2 FirstPageSectionHeaderPos{};
  glm::vec2 SecondPageSectionHeaderPos{};

  void ConfigureImpl();
};
}  // namespace MO6TW
}  // namespace Profile
}  // namespace Impacto