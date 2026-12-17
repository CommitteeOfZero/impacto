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

    PlatinumId = TryGetMember<int>("PlatinumId");
    AllTipsId = TryGetMember<int>("AllTipsId");
    AllCGsId = TryGetMember<int>("AllCGsId");
    AllBGMsId = TryGetMember<int>("AllBGMsId");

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
        SpeedKingId = EnsureGetMember<int>("SpeedKingId");
        CG25PcntId = EnsureGetMember<int>("CG25PcntId");
        CG50PcntId = EnsureGetMember<int>("CG50PcntId");
        CG75PcntId = EnsureGetMember<int>("CG75PcntId");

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
