#pragma once

#include "../../data/achievementsystemcommon.h"

namespace Impacto {
namespace AchievementSystem {
namespace CHLCC {

class AchievementSystem final : public AchievementSystemCommon {
  void UpdateCGAchievements() override;
  void UpdateGameSpecificAchievements() override;
};

}  // namespace CHLCC
}  // namespace AchievementSystem
}  // namespace Impacto