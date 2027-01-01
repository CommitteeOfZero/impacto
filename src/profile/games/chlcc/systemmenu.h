#pragma once

#include "../../../spritesheet.h"
#include "../../../ui/buttonprompt.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CHLCC {
class SystemMenu : public ProfileBase<SystemMenu, ProfileId::CHLCC> {
 public:
  static constexpr int MenuEntriesNumMax = 9;
  static constexpr int STAR_COUNT = 6;

  uint32_t BackgroundColor{};
  Sprite CircleSprite;
  uint32_t FocusTint{};
  glm::vec2 MenuEntriesPositions[MenuEntriesNumMax]{};
  Sprite Background;
  glm::vec2 BackgroundPosition{};

  float MenuLoopDuration{};
  Sprite MenuBackground;
  glm::vec2 MenuBackgroundPosition{};
  Sprite MenuItemsLine;
  glm::vec2 MenuItemsLinePosition{};
  Sprite MainMenuTitleText;
  glm::vec2 MenuTitleTextPosition{};
  glm::vec2 MainMenuLabelRightPosition{};
  float MenuTitleTextAngle{};
  Sprite MenuSelectionDot;
  glm::vec2 MenuSelectionDotPosition{};
  float MenuSelectionDotMultiplier{};
  Sprite MenuSelection;
  glm::vec2 MenuSelectionPosition{};
  std::vector<Sprite> SelectMenuHeader;
  std::vector<glm::vec2> SelectMenuHeaderPositions;
  int SelectMenuHeaderCount{};
  Sprite MenuRunningSelectedLabel;
  glm::vec2 MenuRunningSelectedLabelPosition{};
  float MenuRunningSelectedLabelAngle{};
  UI::ButtonPrompt MenuButtonPrompt;
  glm::vec2 MenuButtonPromptPosition{};
  glm::vec2 MenuTitleTextRightPosition{};
  glm::vec2 MenuCHLCCLabelPosition{};
  float SelectedLabelSpeed{};
  float HoverLerpSpeed{};

  float StarAnimationDuration{};
  float StarRotationSpeed{};
  float LeftAngle{};
  std::array<glm::vec2, STAR_COUNT> StarsOffsetsStart{};
  std::array<glm::vec2, STAR_COUNT> StarsOffsetsEnd{};
  Sprite StarSprite;

  void ConfigureImpl();
};
}  // namespace CHLCC
}  // namespace Profile
}  // namespace Impacto