#include "buttonprompticons.h"
#include "../profile_internal.h"
#include "../patch.h"

namespace Impacto {
namespace Profile {
namespace ButtonPromptIcons {

void Configure() {
  if (!Patch::UniversalButtonIcons) return;

  EnsurePushMemberOfType("ButtonPromptIcons", LUA_TTABLE);

  if (TryPushMember("Controller")) {
    AssertIs(LUA_TTABLE);
    ControllerButtonIcons =
        TryGetMember<decltype(ControllerButtonIcons)>("Buttons").value_or(
            decltype(ControllerButtonIcons){});
    ControllerAxisIcons =
        TryGetMember<decltype(ControllerAxisIcons)>("Axes").value_or(
            decltype(ControllerAxisIcons){});
    ControllerSpecialIcons =
        TryGetMember<decltype(ControllerSpecialIcons)>("Special").value_or(
            decltype(ControllerSpecialIcons){});
    Pop();
  }

  if (TryPushMember("Keyboard")) {
    AssertIs(LUA_TTABLE);
    KeyboardKeyIcons =
        TryGetMember<decltype(KeyboardKeyIcons)>("Keys").value_or(
            decltype(KeyboardKeyIcons){});
    KeyboardSpecialIcons =
        TryGetMember<decltype(KeyboardSpecialIcons)>("Special").value_or(
            decltype(KeyboardSpecialIcons){});
    Pop();
  }

  Pop();
}

}  // namespace ButtonPromptIcons
}  // namespace Profile
}  // namespace Impacto
