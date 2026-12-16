#include "achievementsystem.h"

#include "../../mem.h"
#include "../../profile/scriptvars.h"
#include "../../profile/data/achievementsystem.h"
#include "../../data/tipssystem.h"
#include "../../data/savesystem.h"

namespace Impacto {
namespace AchievementSystem {
namespace CHLCC {

using namespace Impacto::Profile::ScriptVars;

void AchievementSystem::UpdateCGAchievements() {
  int totalCount = 0, unlockedCount = 0;
  SaveSystem::GetViewedEVsCount(&totalCount, &unlockedCount);
  totalCount -= 9;
  int intPercentage = (unlockedCount * 10000) / totalCount;
  if (2499 < intPercentage) {
    UnlockAndShowAchievement(Profile::AchievementSystem::CG25PcntId);
  }
  if (4999 < intPercentage) {
    UnlockAndShowAchievement(Profile::AchievementSystem::CG50PcntId);
  }
  if (7499 < intPercentage) {
    UnlockAndShowAchievement(Profile::AchievementSystem::CG75PcntId);
  }
  if (9999 < intPercentage) {
    UnlockAndShowAchievement(Profile::AchievementSystem::CG100PcntId);
  }
};

void AchievementSystem::UpdateTipsAchievements() {
  size_t readTipsCount = 0;
  size_t totalTips = TipsSystem::GetTipCount();

  const auto* records = TipsSystem::GetTipRecords();
  if (!records) return;

  for (auto tip : *records) {
    readTipsCount += tip.IsUnread ? 0 : 1;
  }

  if (totalTips == readTipsCount) {
    UnlockAndShowAchievement(Profile::AchievementSystem::AllTipsId);
  }
};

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