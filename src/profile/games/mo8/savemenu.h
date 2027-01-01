#pragma once

#include "../../../spritesheet.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace MO8 {
class SaveMenu : public ProfileBase<SaveMenu, ProfileId::MO8> {
 public:
  static int constexpr EntriesPerRow = 2;
  static int constexpr RowsPerPage = 4;

  float EntryStartX{};
  float EntryXPadding{};
  float EntryStartY{};
  float EntryYPadding{};

  Sprite QuickLoadTextSprite;
  Sprite LoadTextSprite;
  Sprite SaveTextSprite;
  glm::vec2 MenuTitleTextPos{};

  Sprite NextButtonSprite;
  Sprite NextButtonHighlightedSprite;
  glm::vec2 NextButtonPosition{};
  Sprite BackButtonSprite;
  Sprite BackButtonHighlightedSprite;
  glm::vec2 BackButtonPosition{};

  Sprite SaveMenuBackgroundSprite;

  void ConfigureImpl();
};
}  // namespace MO8
}  // namespace Profile
}  // namespace Impacto