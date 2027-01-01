#include "optionsmenu.h"
#include "../profile_internal.h"
#include "../games/mo6tw/optionsmenu.h"
#include "../games/mo8/optionsmenu.h"
#include "../games/chlcc/optionsmenu.h"
#include "../games/cclcc/optionsmenu.h"
#include "../../ui/ui.h"
#include "../../log.h"

namespace Impacto {
namespace Profile {

using namespace Impacto::UI;

void OptionsMenu::ConfigureImpl() {
  if (TryPushMember("OptionsMenu")) {
    AssertIs(LUA_TTABLE);

    Type = EnsureGetMember<OptionsMenuType>("Type");

    FadeInDuration = EnsureGetMember<float>("FadeInDuration");
    FadeOutDuration = EnsureGetMember<float>("FadeOutDuration");

    switch (Type) {
      case OptionsMenuType::MO6TW:
        MO6TW::OptionsMenu::Configure();
        break;

      case OptionsMenuType::MO8:
        MO8::OptionsMenu::Configure();
        break;

      case OptionsMenuType::CHLCC:
        CHLCC::OptionsMenu::Configure();
        break;

      case OptionsMenuType::CCLCC:
        CCLCC::OptionsMenu::Configure();
        break;

      case OptionsMenuType::None:
        break;
    }

    Pop();
  }
}

}  // namespace Profile
}  // namespace Impacto