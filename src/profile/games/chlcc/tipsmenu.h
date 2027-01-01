#pragma once

#include "../../../spritesheet.h"
#include "../../../ui/buttonprompt.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CHLCC {
class TipsMenu : public ProfileBase<TipsMenu, ProfileId::CHLCC> {
 public:
  static int constexpr MaxCategoryString = 5;

  uint32_t BackgroundColor{};
  Sprite CircleSprite;
  glm::vec2 MenuTitleTextRightPosition{};
  glm::vec2 MenuTitleTextLeftPosition{};
  float MenuTitleTextAngle{};
  Sprite MenuTitleText;
  glm::vec2 TreePosition{};
  Sprite TipsTree;
  glm::vec2 GradientPosition{};
  Sprite TipsGradient;
  uint32_t EndOfGradientColor{};
  glm::vec2 CurrentTipBackgroundPosition{};
  Sprite CurrentTipBackgroundSprite;
  glm::vec2 ButtonPromptPosition{};
  UI::ButtonPrompt ButtonPromptSprite;
  int TipsStringTable{};
  int CategoryStringIndex{};
  int SortStringIndex{};
  int PageSeparatorIndex{};
  int LockedTipsIndex{};
  int NumberLabelStrIndex{};
  int NewLabelStrIndex{};
  int UnreadLabelStrIndex{};
  uint16_t CategoryString[MaxCategoryString]{};
  glm::vec2 NumberLabelPosition{};
  float NumberLabelFontSize{};
  float NumberFontSize{};
  int DefaultColorIndex{};
  int UnreadColorIndex{};
  RectF TipListEntryBounds;
  float TipListEntryFontSize{};
  float TipListYPadding{};
  float PronunciationFontSize{};
  float NameFontSize{};
  float TipListEntryNameXOffset{};
  float TipListEntryTextOffsetX{};
  glm::vec2 TipsListEntryDotOffset{};
  glm::vec2 TipsListNewDotOffset{};
  RectF NameInitialBounds;
  RectF PronunciationInitialBounds;
  RectF TipsListBounds;
  glm::vec2 TipScrollbarPos{};
  RectF TipsListRenderBounds;
  Sprite TipsEntryHighlightBar;
  Sprite TipsEntryHighlightDot;
  Sprite TipsEntryNewDot;

  Sprite TipsLeftLine;
  Sprite TipsLeftLineHole;
  Sprite TipsLeftLineEnd;
  Sprite TipsLeftLineHoleEnd;
  Sprite TipsListBgBar;
  Sprite TipsListBgBarHole;
  Sprite TipsScrollThumb;
  Sprite TipsScrollTrack;

  glm::vec2 CurrentPagePosition{};
  glm::vec2 TotalPagesPosition{};
  glm::vec2 PageSeparatorPosition{};
  std::vector<Sprite> CurrentPageSprites;
  std::vector<Sprite> TotalPageSprites;
  Sprite PageSeparatorSprite;

  std::vector<Sprite> SelectWordSprites;
  std::vector<glm::vec2> SelectWordPos;

  void ConfigureImpl();
};
}  // namespace CHLCC
}  // namespace Profile
}  // namespace Impacto