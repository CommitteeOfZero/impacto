#pragma once

#include "../../../spritesheet.h"
#include "../../../ui/buttonprompt.h"
#include "../../../games/rne/systemmenu.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace RNE {
class SystemMenu : public ProfileBase<SystemMenu, ProfileId::RNE> {
 public:
  Sprite SkyBackgroundSprite;
  Sprite SkyArrowSprite;
  Sprite SkyTextSprite;
  Sprite ButtonBackgroundSprite;
  UI::ButtonPrompt ButtonPromptsSprite;
  float ButtonBackgroundStartX{};
  float ButtonBackgroundX{};
  float ButtonBackgroundY{};
  float ButtonBackgroundTargetWidth{};
  float ButtonBackgroundSprStartX{};
  float SkyBackgroundBeginX{};
  float SkyBackgroundY{};
  float SkyTextBeginX{};
  float SkyTextY{};
  float MenuEntriesXSkew{};
  float MenuEntriesTargetWidth{};
  float SkyInStartProgress{};
  float SkyOutStartProgress{};
  float SkyMoveDurationIn{};
  float SkyMoveDurationOut{};
  float EntriesMoveDurationIn{};
  float EntriesMoveDurationOut{};
  float HighlightDurationIn{};
  float HighlightDurationOut{};

  void ConfigureImpl();
};
}  // namespace RNE
}  // namespace Profile
}  // namespace Impacto