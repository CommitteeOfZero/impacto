#include "configsystem.h"
#include "profile_internal.h"

namespace Impacto {
namespace Profile {

void ConfigSystem::ConfigureImpl() {
  VoiceMuted.fill(false);
  VoiceVolume.fill(1.0f);
  GroupVolumes.fill(0.5f);

  GroupVolumes[Audio::ACG_BGM] = 0.25f;

  if (TryPushMember("ConfigSystem")) {
    AssertIs(LUA_TTABLE);

    ShowTipsNotification = TryGetMember<bool>("ShowTipsNotification")
                               .value_or(ShowTipsNotification);
    AutoQuickSave =
        TryGetMember<uint8_t>("AutoQuickSave").value_or(AutoQuickSave);
    ControllerType =
        TryGetMember<uint8_t>("ControllerType").value_or(ControllerType);
    AdvanceTextOnDirectionalInput =
        TryGetMember<bool>("AdvanceTextOnDirectionalInput")
            .value_or(AdvanceTextOnDirectionalInput);
    DirectionalInputForTrigger =
        TryGetMember<bool>("DirectionalInputForTrigger")
            .value_or(DirectionalInputForTrigger);
    TriggerStopSkip =
        TryGetMember<bool>("TriggerStopSkip").value_or(TriggerStopSkip);

    TextSpeed = TryGetMember<float>("TextSpeed").value_or(TextSpeed);
    TextSpeedBounds =
        TryGetMember<glm::vec2>("TextSpeedBounds").value_or(TextSpeedBounds);
    AutoSpeed = TryGetMember<float>("AutoSpeed").value_or(AutoSpeed);
    AutoSpeedBounds =
        TryGetMember<glm::vec2>("AutoSpeedBounds").value_or(AutoSpeedBounds);

    SkipRead = TryGetMember<bool>("SkipRead").value_or(SkipRead);
    SyncVoice = TryGetMember<bool>("SyncVoice").value_or(SyncVoice);
    SkipVoice = TryGetMember<bool>("SkipVoice").value_or(SkipVoice);

    std::optional<uint32_t> optionalVoiceCount =
        TryGetMember<uint32_t>("VoiceCount");
    if (optionalVoiceCount) {
      uint32_t voiceCount = optionalVoiceCount.value();
      assert(voiceCount <= Impacto::ConfigSystem::VoiceCount);

      GetMemberArray(std::span(VoiceMuted.data(), voiceCount), "VoiceMuted");
      GetMemberArray(std::span(VoiceVolume.data(), voiceCount), "VoiceVolume");
    }

    ImageSize = TryGetMember<float>("ImageSize").value_or(ImageSize);

    Pop();
  }
}

}  // namespace Profile
}  // namespace Impacto