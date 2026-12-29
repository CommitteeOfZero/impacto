#include "discord.h"
#include "profile_internal.h"

namespace Impacto::Profile::Discord {

void Configure() {
  if (TryPushMember("Discord")) {
    TryGetMember("MenuText", MenuText);
    TryGetMember("GameText", GameText);
    TryGetMember("SceneNames", SceneNames);
    Pop();
  }
}

}  // namespace Impacto::Profile::Discord
