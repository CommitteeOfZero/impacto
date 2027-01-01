#include "mapsystem.h"
#include "../profile_internal.h"

#include "../games/cclcc/mapsystem.h"
#include "../../games/cclcc/mapsystem.h"
#include "../../profile/games/cclcc/mapsystem.h"

namespace Impacto {
namespace Profile {

void MapSystem::ConfigureImpl() {
  if (!TryPushMember("MapSystem")) return;
  AssertIs(LUA_TTABLE);
  CCLCC::MapSystem::Configure();
  Pop();
}

void MapSystem::CreateInstance() {
  if (!Impacto::UI::MapSystem::MapSystemPtr) {
    Impacto::UI::MapSystem::MapSystemPtr = new Impacto::UI::CCLCC::MapSystem;
  }
}

}  // namespace Profile
}  // namespace Impacto