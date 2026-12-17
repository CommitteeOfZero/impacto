#pragma once

#include "../../data/achievementsystemcommon.h"

namespace Impacto::AchievementSystem::CCLCC {

class AchievementSystem final : public AchievementSystemCommon {
  void UpdateCGAchievements() override;
  void UpdateTipsAchievements() override;
};

}  // namespace Impacto::AchievementSystem::CCLCC
