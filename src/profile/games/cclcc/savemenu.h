#pragma once

#include "../../../spritesheet.h"
#include "../../../ui/buttonprompt.h"
#include "../../../ui/savemenu.h"
#include <magic_enum/magic_enum.hpp>
#include <magic_enum/magic_enum_containers.hpp>
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CCLCC {
class SaveMenu : public ProfileBase<SaveMenu, ProfileId::CCLCC> {
 public:
  static int constexpr Pages = 6;

  float EntryStartXL{};
  float EntryStartXR{};
  float EntryStartYL{};
  float EntryStartYR{};
  float EntryYPadding{};
  float PageSwapDuration{};
  glm::vec2 GuidePosition{};
  glm::vec2 MenuTextPosition{};
  glm::vec2 SlotsBackgroundPosition{};
  glm::vec2 PageNumberPosition{};
  glm::vec2 SlotLockedSpritePosition{};
  glm::vec2 NoDataSpritePosition{};

  static int constexpr EntriesPerRow = 2;
  static int constexpr RowsPerPage = 4;
  static int constexpr EntriesPerPage = EntriesPerRow * RowsPerPage;
  uint32_t SaveEntryPrimaryColor{};
  uint32_t LoadEntryPrimaryColor{};
  uint32_t SaveEntrySecondaryColor{};

  magic_enum::containers::array<UI::SaveMenuPageType, Sprite> MenuTextSprite;
  magic_enum::containers::array<UI::SaveMenuPageType, Sprite>
      EntryHighlightedBoxSprite;
  magic_enum::containers::array<UI::SaveMenuPageType, Sprite>
      EntryHighlightedTextSprite;
  magic_enum::containers::array<UI::SaveMenuPageType, Sprite> EntrySlotsSprite;
  magic_enum::containers::array<UI::SaveMenuPageType, UI::ButtonPrompt>
      ButtonGuideSprite;
  magic_enum::containers::array<UI::SaveMenuPageType, Sprite>
      SeparationLineSprite;
  magic_enum::containers::array<UI::SaveMenuPageType, std::array<Sprite, 10>>
      NumberDigitSprite;
  magic_enum::containers::array<UI::SaveMenuPageType, Sprite> NoDataSprite;
  magic_enum::containers::array<UI::SaveMenuPageType, Sprite> BrokenDataSprite;
  magic_enum::containers::array<UI::SaveMenuPageType, Sprite> SlotLockedSprite;
  magic_enum::containers::array<UI::SaveMenuPageType, std::array<Sprite, 6>>
      PageNumSprite;
  magic_enum::containers::array<UI::SaveMenuPageType, Sprite> SaveTimeSprite;

  void ConfigureImpl();
};
}  // namespace CCLCC
}  // namespace Profile
}  // namespace Impacto