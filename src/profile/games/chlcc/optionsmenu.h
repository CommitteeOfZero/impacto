#pragma once

#include "../../../spritesheet.h"
#include "../../../ui/buttonprompt.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CHLCC {
class OptionsMenu : public ProfileBase<OptionsMenu, ProfileId::CHLCC> {
 public:
  uint32_t BackgroundColor{};

  Sprite CircleSprite;

  float ShowPageAnimationStartTime{};
  float ShowPageAnimationDuration{};

  glm::vec2 MenuTitleTextRightPosition{};
  float MenuTitleTextAngle{};
  Sprite MenuTitleText;

  float PageRotationAngle{};
  float PageTransitionDuration{};

  UI::ButtonPrompt ButtonPromptSprite;
  glm::vec2 ButtonPromptPosition{};

  Sprite SelectedSprite;
  float SelectedSlideDuration{};
  Sprite SelectedLabelSprite;
  glm::vec2 SelectedLabelOffset{};
  Sprite SelectedDotSprite;
  glm::vec2 SelectedDotOffset{};
  glm::vec2 SelectedDotVoicesOffset{};
  Sprite VoiceMutedSprite;
  glm::vec2 VoiceMutedOffset{};

  float SelectedLabelBaseSpeed{};
  float SelectedLabelModalDistancePerEntry{};

  Sprite BasicSettingsSprite;
  glm::vec2 BasicSettingsPos{};
  Sprite TextSettingsSprite;
  glm::vec2 TextSettingsPos{};
  Sprite SoundSettingsSprite;
  glm::vec2 SoundSettingsPos{};
  Sprite VoiceSettingsSprite;
  glm::vec2 VoiceSettingsPos{};

  Sprite SliderBarBaseSprite;
  Sprite SliderBarFillSprite;
  float SliderBarFadeDuration{};
  glm::vec2 SliderBarTopRightOffset{};
  glm::vec2 SliderBarFillOffset{};

  Sprite SettingInstantSprite;
  Sprite SettingFastSprite;
  Sprite SettingNormalSprite;
  Sprite SettingSlowSprite;
  Sprite SettingShortSprite;
  Sprite SettingLongSprite;
  Sprite SettingDoSprite;
  Sprite SettingDontSprite;
  Sprite SettingYesSprite;
  Sprite SettingNoSprite;
  Sprite SettingReadSprite;
  Sprite SettingAllSprite;
  Sprite SettingOnTriggerSprite;
  Sprite SettingOnSceneSprite;
  Sprite SettingOnTriggerAndSceneSprite;
  Sprite SettingTypeASprite;
  Sprite SettingTypeBSprite;
  glm::vec2 SettingButtonTopRightOffset{};

  std::array<glm::vec2, 8> TextPageEntryPositions{};
  std::array<glm::vec2, 6> SoundPageEntryPositions{};
  std::array<glm::vec2, 11> VoicePageEntryPositions{};

  std::array<bool, 2> TriggerStopSkipValues{};
  std::array<bool, 2> ShowTipsNotificationValues{};
  std::array<uint8_t, 4> AutoQuickSaveValues{};
  std::array<uint8_t, 2> ControllerTypeValues{};
  std::array<float, 4> TextSpeedValues{};
  std::array<float, 3> AutoSpeedValues{};
  std::array<bool, 2> SkipReadValues{};
  std::array<bool, 2> SyncVoiceValues{};
  std::array<bool, 2> SkipVoiceValues{};

  void ConfigureImpl();
};
}  // namespace CHLCC
}  // namespace Profile
}  // namespace Impacto