#pragma once

#include "../../ui/ui.h"
#include "../../ui/buttonprompt.h"
#include "../profilebase.h"

namespace Impacto {
namespace Profile {
class GameSpecific : public ProfileBase<GameSpecific> {
 public:
  Impacto::UI::GameSpecificType GameSpecificType =
      Impacto::UI::GameSpecificType::None;

  std::optional<std::vector<UI::ButtonPrompt>> UIButtonGuideSprites;
  std::optional<RectF> UIButtonGuideEndDisp;
  Sprite MonitorScanline;

  std::vector<Sprite> ButterflySprites;
  uint8_t ButterflyFrameCount{};
  float ButterflyFlapFrameDuration{};
  float ButterflyFadeDuration{};

  Sprite BubbleSpriteSmall;
  Sprite BubbleSpriteBig;
  float BubbleFadeDuration{};

  Sprite EyecatchStar;

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto