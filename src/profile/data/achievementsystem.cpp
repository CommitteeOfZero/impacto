#include "achievementsystem.h"
#include "../../games/chlcc/achievementsystem.h"
#include "../../games/cclcc/achievementsystem.h"
#include "../profile_internal.h"

namespace Impacto {
namespace Profile {

template <>
struct TryGetImpl<AchievementSystem::AchievementDef> {
  static std::optional<AchievementSystem::AchievementDef> Call() {
    if (!lua_istable(LuaState, -1)) return std::nullopt;
    auto nameOpt = TryGetMember<std::string>("Name");
    auto descriptionOpt = TryGetMember<std::string>("Description");
    auto rarityOpt =
        TryGetMember<Impacto::AchievementSystem::AchievementRarity>("Rarity");
    auto iconPathOpt = TryGetMember<std::string>("IconPath");
    bool hidden = TryGetMember<bool>("Hidden").value_or(false);

    if (!nameOpt || !descriptionOpt || !rarityOpt || !iconPathOpt)
      return std::nullopt;

    return AchievementSystem::AchievementDef{
        .Name = std::move(*nameOpt),
        .Description = std::move(*descriptionOpt),
        .Hidden = hidden,
        .Rarity = *rarityOpt,
        .IconPath = std::move(*iconPathOpt),
    };
  }
};

template <>
struct TryGetImpl<AchievementSystem::CGAchievement> {
  static std::optional<AchievementSystem::CGAchievement> Call() {
    if (!lua_istable(LuaState, -1)) return std::nullopt;
    const std::optional<size_t> achievementId =
        TryGetMember<size_t>("AchievementId");
    const std::optional<size_t> cgsRequired =
        TryGetMember<size_t>("CGsRequired");

    if (!achievementId.has_value() || !cgsRequired.has_value())
      return std::nullopt;

    return AchievementSystem::CGAchievement{
        .AchievementId = *achievementId,
        .CGsRequired = *cgsRequired,
    };
  }
};

}  // namespace Profile

namespace Profile {
namespace AchievementSystem {

using namespace Impacto::AchievementSystem;

void Configure() {
  if (TryPushMember("AchievementData")) {
    AssertIs(LUA_TTABLE);
    Type = EnsureGetMember<AchievementDataType>("Type");
    if (Type == AchievementDataType::None) {
      Implementation = std::make_unique<NullAchievementSystem>();
      Pop();
      return;
    }

    PlatinumId = TryGetMember<size_t>("PlatinumId");
    AllTipsId = TryGetMember<size_t>("AllTipsId");
    AllBGMsId = TryGetMember<size_t>("AllBGMsId");
    TryGetMember<std::vector<CGAchievement>>("CGAchievements", CGAchievements);

    Achievements = EnsureGetMember<std::vector<AchievementDef>>("Achievements");
    AchievementDataPath = EnsureGetMember<std::string>("AchievementSystem");
    LockedIconPath =
        TryGetMember<std::string>("LockedIconPath").value_or(std::string());

    switch (Type) {
      using enum AchievementDataType;
      case Common: {
        Implementation = std::make_unique<AchievementSystemCommon>();
      } break;

      case CHLCC: {
        SpeedKingId = EnsureGetMember<size_t>("SpeedKingId");

        Implementation =
            std::make_unique<AchievementSystem::CHLCC::AchievementSystem>();
      } break;

      case CCLCC: {
        Implementation =
            std::make_unique<AchievementSystem::CCLCC::AchievementSystem>();
      } break;

      case None: {
        assert(false);
      } break;
    }

    Pop();
  }
}
}  // namespace AchievementSystem
}  // namespace Profile
}  // namespace Impacto
