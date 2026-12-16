#include "delusiontrigger.h"
#include "../../profile_internal.h"

#include "../../../ui/ui.h"
#include "../../../games/cclcc/delusiontrigger.h"
namespace Impacto {
namespace Profile {
namespace CCLCC {
namespace DelusionTrigger {

void Configure() {
  if (!TryPushMember("DelusionTrigger")) return;
  AssertIs(LUA_TTABLE);

  DragDelta = EnsureGetMember<float>("DragDelta");

  DelusionTriggerCount = EnsureGetMember<size_t>("DelusionTriggerCount");
  PositiveTriggerCount = EnsureGetMember<size_t>("PositiveTriggerCount");
  NegativeTriggerCount = EnsureGetMember<size_t>("NegativeTriggerCount");

  FirstDelusionTriggerAchievementId =
      EnsureGetMember<size_t>("FirstDelusionTriggerAchievementId");
  AllPositiveDelusionTriggersAchievementId =
      EnsureGetMember<size_t>("AllPositiveDelusionTriggersAchievementId");
  AllNegativeDelusionTriggersAchievementId =
      EnsureGetMember<size_t>("AllNegativeDelusionTriggersAchievementId");
  AllDelusionTriggersAchievementId =
      EnsureGetMember<size_t>("AllDelusionTriggersAchievementId");

  Pop();
}

}  // namespace DelusionTrigger
}  // namespace CCLCC
}  // namespace Profile
}  // namespace Impacto
