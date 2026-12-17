#include "achievementsystem.h"

#include "../../data/tipssystem.h"
#include "../../data/savesystem.h"

namespace Impacto::AchievementSystem::CCLCC {

void AchievementSystem::UpdateCGAchievements() {
  int totalCount = 0, unlockedCount = 0;
  SaveSystem::GetViewedEVsCount(&totalCount, &unlockedCount);

  if (totalCount == unlockedCount) {
    UnlockAndShowAchievement(20);
  }
}

void AchievementSystem::UpdateTipsAchievements() {
  size_t unlockedTipsCount = 0;
  size_t totalTips = TipsSystem::GetTipCount();

  for (size_t idx = 0; idx < totalTips; idx++) {
    unlockedTipsCount += !TipsSystem::GetTipLockedState(idx);
  }

  if (totalTips == unlockedTipsCount) {
    UnlockAndShowAchievement(21);
  }
}

}  // namespace Impacto::AchievementSystem::CCLCC
