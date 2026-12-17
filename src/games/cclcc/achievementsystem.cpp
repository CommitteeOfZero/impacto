#include "achievementsystem.h"

#include "../../data/savesystem.h"
#include "../../profile/games/cclcc/librarymenu.h"
#include "../../profile/data/achievementsystem.h"

namespace Impacto::AchievementSystem::CCLCC {

using namespace Impacto::Profile::AchievementSystem;

void AchievementSystem::UpdateBGMAchievements() {
  if (!AllBGMsId.has_value()) return;

  if (std::ranges::all_of(Profile::CCLCC::LibraryMenu::MusicBGMFlagIds,
                          SaveSystem::GetBgmFlag)) {
    UnlockAndShowAchievement(*AllBGMsId);
  }
}

}  // namespace Impacto::AchievementSystem::CCLCC
