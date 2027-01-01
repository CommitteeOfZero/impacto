#pragma once

#include "../../../spritesheet.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CCLCC {
class DelusionTrigger : public ProfileBase<DelusionTrigger, ProfileId::CCLCC> {
 public:
  float DragDelta{};

  size_t DelusionTriggerCount{};
  size_t PositiveTriggerCount{};
  size_t NegativeTriggerCount{};

  size_t FirstDelusionTriggerAchievementId{};
  size_t AllPositiveDelusionTriggersAchievementId{};
  size_t AllNegativeDelusionTriggersAchievementId{};
  size_t AllDelusionTriggersAchievementId{};

  void ConfigureImpl();
};
}  // namespace CCLCC
}  // namespace Profile
}  // namespace Impacto