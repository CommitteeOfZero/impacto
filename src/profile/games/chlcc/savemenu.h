#pragma once

#include "../../../spritesheet.h"
#include "../../../ui/buttonprompt.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CHLCC {
class SaveMenu : public ProfileBase<SaveMenu, ProfileId::CHLCC> {
 public:
  static int constexpr Pages = 8;
  static int constexpr EntriesPerPage = 6;

  float EntryStartX{};
  float EntryXPadding{};
  float EntryStartY{};
  float EntryYPadding{};

  uint32_t SaveBackgroundColor{};
  uint32_t LoadBackgroundColor{};
  uint32_t QuickLoadBackgroundColor{};
  Sprite SaveCircle;
  Sprite LoadCircle;
  Sprite QuickLoadCircle;
  Sprite QuickLoadTextSprite;
  Sprite LoadTextSprite;
  Sprite SaveTextSprite;
  glm::vec2 MenuTitleTextLeftPos{};
  glm::vec2 MenuTitleTextRightPos{};
  float MenuTitleTextAngle{};

  glm::vec2 SaveListPosition{};
  Sprite SaveListSprite;
  glm::vec2 EntryPositions[EntriesPerPage]{};
  Sprite QuickLoadEntrySprite;
  Sprite SaveEntrySprite;
  Sprite LoadEntrySprite;
  Sprite SelectionMarkerSprite;
  glm::vec2 SelectionMarkerOffset{};
  Sprite EntryHighlightedSprite;
  Sprite LockedSymbolSprite;
  glm::vec2 LockedSymbolRelativePos{};
  glm::vec2 ThumbnailRelativePos{};
  glm::vec2 PageNumBackgroundPos{};
  Sprite PageNumBackgroundSprite;
  glm::vec2 CurrentPageNumPos{};
  Sprite BigDigits[10];
  glm::vec2 PageNumSeparatorSlashPos{};
  Sprite PageNumSeparatorSlashSprite;
  glm::vec2 MaxPageNumPos{};
  Sprite MaxPageNumSprite;
  glm::vec2 ButtonPromptPosition{};
  UI::ButtonPrompt ButtonPromptSprite;
  std::vector<glm::vec2> SelectDataTextPositions;
  std::vector<Sprite> SelectDataTextSprites;

  glm::vec2 EntryNumberHintTextRelativePos{};
  glm::vec2 EntryNumberTextRelativePos{};
  glm::vec2 SceneTitleTextRelativePos{};
  glm::vec2 NoDataTextRelativePos{};
  glm::vec2 PlayTimeHintTextRelativePos{};
  glm::vec2 PlayTimeTextRelativePos{};
  glm::vec2 SaveDateHintTextRelativePos{};
  glm::vec2 SaveDateTextRelativePos{};
  glm::vec2 SaveHourTextRelativePos{};
  float MaxTitleWidth{};
  float MaxDateTimeWidth{};

  void ConfigureImpl();
};
}  // namespace CHLCC
}  // namespace Profile
}  // namespace Impacto