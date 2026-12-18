#pragma once

#include "../../../spritesheet.h"

namespace Impacto {
namespace Profile {
namespace CCLCC {
namespace DelusionTrigger {

inline float DragDelta;

inline size_t DelusionTriggerCount;
inline size_t PositiveTriggerCount;
inline size_t NegativeTriggerCount;

inline size_t FirstDelusionTriggerAchievementId;
inline size_t AllPositiveDelusionTriggersAchievementId;
inline size_t AllNegativeDelusionTriggersAchievementId;
inline size_t AllDelusionTriggersAchievementId;

void Configure();

}  // namespace DelusionTrigger
}  // namespace CCLCC
}  // namespace Profile
}  // namespace Impacto