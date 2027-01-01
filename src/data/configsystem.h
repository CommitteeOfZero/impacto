#pragma once

#include "../audio/audiocommon.h"
#include <array>
#include <cstdint>

namespace Impacto {
namespace ConfigSystem {

constexpr int VoiceCount = 33;

enum class AutoQuickSaveType : uint8_t {
  Never = 0,
  OnTrigger = (1 << 0),
  OnScene = (1 << 1),
};

// Add new tips to the tips notification rendering queue
inline bool ShowTipsNotification = true;

// When should the game automatically quick save
inline uint8_t AutoQuickSave =
    +AutoQuickSaveType::OnTrigger | +AutoQuickSaveType::OnScene;

// What controller scheme to use
inline uint8_t ControllerType = 0;

// Advance text on L/R stick, arrow keys, etc.
inline bool AdvanceTextOnDirectionalInput = false;

// Interact with trigger using left and right input in addition
// to their regular counterparts
inline bool DirectionalInputForTrigger = false;

// Stop skip mode when reaching a trigger
// (e.g. delusion trigger, phone trigger, etc.)
inline bool TriggerStopSkip = true;

// Typewriter animation speed
inline float TextSpeed = 768.0f / 60.0f;

// Speed to skip in auto mode (MessWaitSpeed)
inline float AutoSpeed = 768.0f / 60.0f;

// Only skip read text
inline bool SkipRead = true;

// Sync text speed with voice line duration
inline bool SyncVoice = true;

// Stop voice line after dialogue progression
inline bool SkipVoice = false;

// Individual character mute/volume settings
inline std::array<bool, VoiceCount> VoiceMuted{};
inline std::array<float, VoiceCount> VoiceVolume{};

// Scalar for the viewport to render onto the window
inline float ImageSize = 1.0f;

void Init();
void ResetToDefault();

}  // namespace ConfigSystem
}  // namespace Impacto
