#pragma once

#include "../../../spritesheet.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace MO6TW {
class TipsMenu : public ProfileBase<TipsMenu, ProfileId::MO6TW> {
 public:
  static int constexpr ThumbnailCount = 37;
  static int constexpr MaxCategoryString = 5;

  Sprite TipThumbnails[ThumbnailCount];
  Sprite TipTextOnlyThumbnail;
  glm::vec2 ThumbnailPosition{};
  uint16_t CategoryString[MaxCategoryString]{};

  int DefaultColorIndex{};
  int UnreadColorIndex{};
  RectF NameInitialBounds;
  float NameFontSize{};
  RectF PronunciationInitialBounds;
  float PronunciationFontSize{};
  RectF CategoryInitialBounds;
  float CategoryEndX{};
  float CategoryFontSize{};
  int SortStringTable{};
  int SortStringIndex{};
  float TipListInitialY{};
  int TipListCategoriesPerPage{};
  int TipListMaxPages{};
  RectF TipListEntryBounds;
  float TipListEntryFontSize{};
  float TipListYPadding{};
  glm::vec2 TipListEntryHighlightOffset{};
  float TipListEntryNameXOffset{};
  std::string TipListEntryNewText;
  float TipListEntryNewOffset{};
  int TipListEntryLockedTable{};
  int TipListEntryLockedIndex{};
  int NumberLabelStrTable{};
  int NumberLabelStrIndex{};
  glm::vec2 NumberLabelPosition{};
  float NumberLabelFontSize{};
  RectF NumberBounds;
  float NumberFontSize{};
  int PageSeparatorTable{};
  int PageSeparatorIndex{};
  glm::vec2 PageSeparatorPosition{};
  float PageSeparatorFontSize{};
  RectF CurrentPageBounds;
  RectF TotalPagesBounds;

  void ConfigureImpl();
};
}  // namespace MO6TW
}  // namespace Profile
}  // namespace Impacto