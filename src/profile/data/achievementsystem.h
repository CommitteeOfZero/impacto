#pragma once

#include <string>
#include <vector>
#include <optional>

#include "../../data/achievementsystem.h"
#include "../../data/achievementsystemcommon.h"
#include "../profilebase.h"

namespace Impacto {
namespace Profile {
class AchievementSystem : public ProfileBase<AchievementSystem> {
 public:
  Impacto::AchievementSystem::AchievementDataType Type =
      Impacto::AchievementSystem::AchievementDataType::None;

  std::string AchievementDataPath;
  std::string LockedIconPath;

  // Common
  // technically it's possible for a game to not have a platinum/100% on console
  std::optional<size_t> PlatinumId;
  std::optional<size_t> AllTipsId;
  std::optional<size_t> AllBGMsId;

  struct CGAchievement {
    size_t AchievementId;
    size_t CGsRequired;
  };
  std::vector<CGAchievement> CGAchievements;

  // CHLCC
  size_t SpeedKingId{};

  struct AchievementDef {
    std::string Name;
    std::string Description;
    bool Hidden;
    Impacto::AchievementSystem::AchievementRarity Rarity;
    std::string IconPath;
  };
  std::vector<AchievementDef> Achievements;

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto