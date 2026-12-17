#pragma once

#include "../../data/achievementsystemcommon.h"

namespace Impacto::AchievementSystem::CCLCC {

class AchievementSystem final : public AchievementSystemCommon {
  void UpdateCGAchievements() override;
  void UpdateTipsAchievements() override;
  void UpdateBGMAchievements() override;
};

}  // namespace Impacto::AchievementSystem::CCLCC
