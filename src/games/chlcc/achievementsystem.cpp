#include "achievementsystem.h"

#include "../../mem.h"
#include "../../profile/scriptvars.h"
#include "../../profile/data/achievementsystem.h"

namespace Impacto {
namespace AchievementSystem {
namespace CHLCC {

using namespace Impacto::Profile::ScriptVars;
using namespace Impacto::Profile::AchievementSystem;

void AchievementSystem::UpdateGameSpecificAchievements() {
  if (!GetFlag(SF_MESALLSKIP)) return;
  constexpr int SKIP_TIME_GOAL = 10800;

  int skipFrames = ScrWork[SW_SKIPTIME] + 1;

  if (skipFrames >= SKIP_TIME_GOAL) {
    UnlockAndShowAchievement(Profile::AchievementSystem::SpeedKingId);
    skipFrames = SKIP_TIME_GOAL;
  }
  ScrWork[SW_SKIPTIME] = skipFrames;
};

}  // namespace CHLCC
}  // namespace AchievementSystem
}  // namespace Impacto