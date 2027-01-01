#include "configsystem.h"
#include "../profile/configsystem.h"
#include "../audio/audiosystem.h"

#include <algorithm>

namespace Impacto {
namespace ConfigSystem {

void Init() {
  Profile::ConfigSystem::Configure();
  ResetToDefault();
}

void ResetToDefault() {
  const auto& defaults = Profile::ConfigSystem::Get();

  ShowTipsNotification = defaults.ShowTipsNotification;
  AutoQuickSave = defaults.AutoQuickSave;
  ControllerType = defaults.ControllerType;
  AdvanceTextOnDirectionalInput = defaults.AdvanceTextOnDirectionalInput;
  DirectionalInputForTrigger = defaults.DirectionalInputForTrigger;
  TriggerStopSkip = defaults.TriggerStopSkip;

  TextSpeed = defaults.TextSpeed;
  AutoSpeed = defaults.AutoSpeed;

  SkipRead = defaults.SkipRead;
  SyncVoice = defaults.SyncVoice;
  SkipVoice = defaults.SkipVoice;

  std::ranges::copy(defaults.VoiceMuted, VoiceMuted.begin());
  std::ranges::copy(defaults.VoiceVolume, VoiceVolume.begin());
  std::ranges::copy(defaults.GroupVolumes, Audio::GroupVolumes.begin());

  ImageSize = defaults.ImageSize;
}

}  // namespace ConfigSystem
}  // namespace Impacto
