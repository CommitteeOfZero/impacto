#pragma once

#include <string>
#include <vector>
#include <optional>

#include "../../data/achievementsystem.h"
#include "../../data/achievementsystemcommon.h"

namespace Impacto {
namespace Profile {
namespace AchievementSystem {

inline Impacto::AchievementSystem::AchievementDataType Type =
    Impacto::AchievementSystem::AchievementDataType::None;

inline std::string AchievementDataPath;
inline std::string LockedIconPath;

// Common
// technically it's possible for a game to not have a platinum/100% on console
inline std::optional<size_t> PlatinumId;
inline std::optional<size_t> AllTipsId;
inline std::optional<size_t> AllBGMsId;

struct CGAchievement {
  size_t AchievementId;
  size_t CGsRequired;
};
inline std::vector<CGAchievement> CGAchievements;

// CHLCC
inline size_t SpeedKingId;

struct AchievementDef {
  std::string Name;
  std::string Description;
  bool Hidden;
  Impacto::AchievementSystem::AchievementRarity Rarity;
  std::string IconPath;
};
inline std::vector<AchievementDef> Achievements;

void Configure();

}  // namespace AchievementSystem
}  // namespace Profile
}  // namespace Impacto