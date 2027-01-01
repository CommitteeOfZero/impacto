#pragma once

#include "../../../spritesheet.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace MO8 {
class OptionsMenu : public ProfileBase<OptionsMenu, ProfileId::MO8> {
 public:
  Sprite BackgroundSprite;

  Sprite NextButtonSprite;
  Sprite NextButtonHighlightedSprite;
  glm::vec2 NextButtonPosition{};
  Sprite BackButtonSprite;
  Sprite BackButtonHighlightedSprite;
  glm::vec2 BackButtonPosition{};

  Sprite SliderTrackSprite;
  Sprite SliderFillSprite;
  Sprite SliderThumbSprite;

  Sprite ButtonHighlight;
  glm::vec2 PageLabelPosition{};
  glm::vec2 ListStartingPosition{};
  glm::vec2 ListPadding{};
  glm::vec2 OptionGroupItemsOffset{};
  glm::vec2 OptionGroupSliderOffset{};

  static int constexpr TextSpeedOptionsNumMax = 4;

  Sprite TextPageLabel;
  Sprite TextSpeedOptionsLabel;
  Sprite TextSpeedOptionsLabelH;
  int TextSpeedOptionsNum{};
  Sprite TextSpeedOptionsSprites[TextSpeedOptionsNumMax];
  Sprite TextSpeedOptionsHSprites[TextSpeedOptionsNumMax];

  static int constexpr AutoModeOptionsNumMax = 3;

  Sprite AutoModeOptionsLabel;
  Sprite AutoModeOptionsLabelH;
  int AutoModeOptionsNum{};
  Sprite AutoModeOptionsSprites[AutoModeOptionsNumMax];
  Sprite AutoModeOptionsHSprites[AutoModeOptionsNumMax];

  static int constexpr SkipModeOptionsNumMax = 3;

  Sprite SkipModeOptionsLabel;
  Sprite SkipModeOptionsLabelH;
  int SkipModeOptionsNum{};
  Sprite SkipModeOptionsSprites[SkipModeOptionsNumMax];
  Sprite SkipModeOptionsHSprites[SkipModeOptionsNumMax];

  static int constexpr SoundOptionsNumMax = 2;

  int SoundModeOptionsNum{};
  Sprite SoundPageLabel;
  Sprite SoundModeOptionsSprites[SoundOptionsNumMax];
  Sprite SoundModeOptionsHSprites[SoundOptionsNumMax];

  Sprite VoiceSyncOptionsLabel;
  Sprite VoiceSyncOptionsLabelH;

  Sprite VoiceSkipOptionsLabel;
  Sprite VoiceSkipOptionsLabelH;

  Sprite VoiceHighlightOptionsLabel;
  Sprite VoiceHighlightOptionsLabelH;

  Sprite BgmVolumeLabel;
  Sprite BgmVolumeLabelH;
  Sprite VoiceVolumeLabel;
  Sprite VoiceVolumeLabelH;
  Sprite SeVolumeLabel;
  Sprite SeVolumeLabelH;
  Sprite SystemSeVolumeLabel;
  Sprite SystemSeVolumeLabelH;
  Sprite CharacterVoiceVolumeLabel;
  Sprite CharacterVoiceVolumeLabelH;

  Sprite OtherPageLabel;

  static int constexpr QuickSaveOptionsNumMax = 3;

  Sprite QuickSaveOptionsLabel;
  Sprite QuickSaveOptionsLabelH;
  int QuickSaveOptionsNum{};
  Sprite QuickSaveOptionsSprites[QuickSaveOptionsNumMax];
  Sprite QuickSaveOptionsHSprites[QuickSaveOptionsNumMax];

  void ConfigureImpl();
};
}  // namespace MO8
}  // namespace Profile
}  // namespace Impacto