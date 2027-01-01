#include "achievementsystem.h"

#include "../../data/savesystem.h"
#include "../../profile/games/cclcc/librarymenu.h"
#include "../../profile/data/achievementsystem.h"

namespace Impacto::AchievementSystem::CCLCC {

void AchievementSystem::UpdateBGMAchievements() {
  if (!Profile::AchievementSystem::Get().AllBGMsId.has_value()) return;

  if (std::ranges::all_of(Profile::CCLCC::LibraryMenu::Get().MusicBGMFlagIds,
                          SaveSystem::GetBgmFlag)) {
    UnlockAchievement(*Profile::AchievementSystem::Get().AllBGMsId);
  }
}

}  // namespace Impacto::AchievementSystem::CCLCC
