#include "commonmenu.h"
#include "../profile_internal.h"
#include "../../ui/ui.h"
#include "../games/chlcc/commonmenu.h"

namespace Impacto {
namespace Profile {

void CommonMenu::ConfigureImpl() {
  if (TryPushMember("CommonMenu")) {
    AssertIs(LUA_TTABLE);

    Type = EnsureGetMember<UI::CommonMenuType>("Type");

    if (Type == UI::CommonMenuType::CHLCC) {
      CHLCC::CommonMenu::Configure();
    }

    Pop();
  }
}

}  // namespace Profile
}  // namespace Impacto