#pragma once

#include "../../../spritesheet.h"
#include "../../../ui/buttonprompt.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CCLCC {
class TipsMenu : public ProfileBase<TipsMenu, ProfileId::CCLCC> {
 public:
  UI::ButtonPrompt TipsGuideSprite;
  Sprite TipsHighlightedSprite;
  Sprite TipsNewSprite;

  glm::vec2 TipsGuidePosition{};

  int TipsTextTableIndex{};
  int TipsTextSortStringIndex{};
  int TipsTextEntryLockedIndex{};
  float TipsTextPageHeight{};

  RectF TipsEntryBounds;
  float TipsEntryYPadding{};
  glm::vec2 TipEntryNewOffset{};
  glm::vec2 TipsEntryNameOffset{};
  glm::vec2 TipsEntryNumberOffset{};
  glm::vec2 TipsEntryHighlightOffset{};
  int TipsEntryNumberFontSize{};
  int TipsEntryNameFontSize{};
  RectF TipsTabBounds;

  Sprite TipsHighlightedTabSprite;
  glm::vec2 TipsTabNameDisplay{};
  int TipsHighlightedTabAdder{};

  glm::vec2 CategoryPos{};
  int CategoryFontSize{};
  glm::vec2 NamePos{};
  int NameFontSize{};
  glm::vec2 PronunciationPos{};
  int PronunciationFontSize{};
  glm::vec2 NumberPos{};
  int NumberFontSize{};

  uint32_t TipsEntryNameUnreadColor{};
  uint32_t TipsMenuDarkTextColor{};

  Sprite TipsScrollThumbSprite;
  float TipsScrollThumbLength{};
  int TipsScrollYStart{};
  int TipsScrollYEnd{};
  int TipsScrollEntriesX{};
  int TipsScrollDetailsX{};

  SpriteSheet TipsMaskSheet;

  float TransitionInDuration{};
  float TransitionOutDuration{};

  void ConfigureImpl();
};
}  // namespace CCLCC
}  // namespace Profile
}  // namespace Impacto