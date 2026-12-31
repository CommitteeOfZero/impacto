#include "discord.h"
#include "profile_internal.h"

namespace Impacto::Profile::Discord {

void Configure() {
  if (TryPushMember("Discord")) {
    ApplicationId = TryGetMember<std::string>("ApplicationId");
    Image = TryGetMember<std::string>("Image");
    MenuText = EnsureGetMember<std::string>("MenuText");
    GameText = EnsureGetMember<std::string>("GameText");
    TryGetMember("SceneNames", SceneNames);
    Pop();
  }
}

}  // namespace Impacto::Profile::Discord
