#include "trophymenu.h"
#include "../profile_internal.h"
#include "../games/chlcc/trophymenu.h"
#include "../../ui/ui.h"
#include "../../log.h"

namespace Impacto {
namespace Profile {

using namespace Impacto::UI;

void TrophyMenu::ConfigureImpl() {
  if (TryPushMember("TrophyMenu")) {
    AssertIs(LUA_TTABLE);

    Type = EnsureGetMember<TrophyMenuType>("Type");

    if (Type == TrophyMenuType::CHLCC) {
      CHLCC::TrophyMenu::Configure();
    }

    Pop();
  }
}

}  // namespace Profile
}  // namespace Impacto