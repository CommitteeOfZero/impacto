#pragma once

#include "../../../spritesheet.h"
#include "../../../ui/buttonprompt.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CHLCC {
class ClearListMenu : public ProfileBase<ClearListMenu, ProfileId::CHLCC> {
 public:
  static int constexpr Endings = 8;

  uint32_t BackgroundColor{};
  Sprite CircleSprite;
  glm::vec2 MenuTitleTextRightPosition{};
  glm::vec2 MenuTitleTextLeftPosition{};
  float MenuTitleTextAngle{};
  Sprite MenuTitleText;

  glm::vec2 LabelPosition{};
  Sprite ClearListLabel;
  glm::vec2 TimePositions[6]{};
  glm::vec2 EndingCountPosition{};
  glm::vec2 TIPSCountPositions[3]{};
  glm::vec2 AlbumPositions[3]{};
  Sprite Digits[10];
  glm::vec2 ListPosition{};
  Sprite EndingList;
  glm::vec2 BoxPositions[Endings]{};
  Sprite EndingBox;
  glm::vec2 ThumbnailPositions[Endings]{};
  Sprite EndingThumbnails[Endings];
  Sprite LockedThumbnail;
  glm::vec2 ButtonPromptPosition{};
  UI::ButtonPrompt ButtonPromptSprite;

  void ConfigureImpl();
};
}  // namespace CHLCC
}  // namespace Profile
}  // namespace Impacto