#pragma once

#include "../../../spritesheet.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace MO6TW {
class SaveMenu : public ProfileBase<SaveMenu, ProfileId::MO6TW> {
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

  Sprite QuickLoadEntrySprite;
  Sprite QuickLoadEntryHighlightedSprite;
  Sprite SaveEntrySprite;
  Sprite SaveEntryHighlightedSprite;
  Sprite LoadEntrySprite;
  Sprite LoadEntryHighlightedSprite;

  Sprite SaveMenuBackgroundSprite;

  void ConfigureImpl();
};
}  // namespace MO6TW
}  // namespace Profile
}  // namespace Impacto