#pragma once

#include "../audio/audiocommon.h"
#include "../data/configsystem.h"
#include "profilebase.h"
#include <array>
#include <glm/glm.hpp>

namespace Impacto {
namespace Profile {

class ConfigSystem : public ProfileBase<ConfigSystem> {
 public:
  bool ShowTipsNotification = true;
  uint8_t AutoQuickSave = +Impacto::ConfigSystem::AutoQuickSaveType::OnTrigger |
                          +Impacto::ConfigSystem::AutoQuickSaveType::OnScene;
  uint8_t ControllerType = 0;
  bool AdvanceTextOnDirectionalInput = false;
  bool DirectionalInputForTrigger = false;
  bool TriggerStopSkip = true;

  float TextSpeed = 768.0f / 60.0f;
  glm::vec2 TextSpeedBounds = glm::vec2(256.0f, 4096.0f) / 60.0f;
  float AutoSpeed = 768.0f / 60.0f;
  // Menu is essentially auto *time* as opposed to auto *speed*
  glm::vec2 AutoSpeedBounds = glm::vec2(2048.0f, 256.0f) / 60.0f;

  bool SkipRead = true;
  bool SyncVoice = true;
  bool SkipVoice = false;

  std::array<bool, Impacto::ConfigSystem::VoiceCount> VoiceMuted{};
  std::array<float, Impacto::ConfigSystem::VoiceCount> VoiceVolume{};
  std::array<float, Audio::ACG_Count> GroupVolumes{};

  float ImageSize = 1.0f;

  void ConfigureImpl();
};

}  // namespace Profile
}  // namespace Impacto