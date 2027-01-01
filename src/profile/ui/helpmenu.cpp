#include "helpmenu.h"
#include "../profile_internal.h"
#include "../games/cclcc/helpmenu.h"
#include "../../ui/ui.h"
#include "../../log.h"

namespace Impacto {
namespace Profile {

using namespace Impacto::UI;

void HelpMenu::ConfigureImpl() {
  if (TryPushMember("HelpMenu")) {
    AssertIs(LUA_TTABLE);

    Type = EnsureGetMember<HelpMenuType>("Type");

    if (Type == HelpMenuType::CCLCC) {
      CCLCC::HelpMenu::Configure();
    }

    Pop();
  }
}

}  // namespace Profile
}  // namespace Impacto
