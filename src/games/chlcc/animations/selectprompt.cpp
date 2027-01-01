#include "selectprompt.h"
#include "../../../profile/games/chlcc/commonmenu.h"

namespace Impacto {
namespace UI {
namespace CHLCC {

SelectPromptAnimation::SelectPromptAnimation() {
  Direction = AnimationDirection::In;
  LoopMode = AnimationLoopMode::Loop;
  DurationIn = Profile::CHLCC::CommonMenu::Get().MenuSelectPromptDuration;
  DurationOut = 0.0f;
}

void SelectPromptAnimation::Draw(const std::span<const Sprite> sprites,
                                 const std::span<const glm::vec2> positions,
                                 const glm::vec2 offset) {
  const auto& commonMenu = Profile::CHLCC::CommonMenu::Get();
  const auto currentLetter =
      static_cast<size_t>(Progress * commonMenu.MenuSelectPromptDuration /
                          commonMenu.MenuSelectPromptInterval);
  for (size_t i = 0; i < sprites.size(); i++) {
    if (currentLetter < i) break;
    const glm::vec2 pos = positions[i];
    const float alpha = i == currentLetter
                            ? (Progress * commonMenu.MenuSelectPromptDuration -
                               i * commonMenu.MenuSelectPromptInterval) /
                                  commonMenu.MenuSelectPromptInterval
                            : 1.0f;
    Renderer->DrawSprite(sprites[i], pos + offset,
                         glm::vec4(1.0f, 1.0f, 1.0f, alpha));
  }
}

}  // namespace CHLCC
}  // namespace UI
}  // namespace Impacto