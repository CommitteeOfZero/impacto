#pragma once

#include "../../../spritesheet.h"
#include "../../../games/cclcc/titlemenu.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CCLCC {
class TitleMenu : public ProfileBase<TitleMenu, ProfileId::CCLCC> {
 public:
  Sprite BackgroundSprite;
  Sprite MainBackgroundSprite;
  Sprite CopyrightTextSprite;
  Sprite MenuSprite;
  Sprite ItemHighlightSprite;
  Sprite ItemHighlightPointerSprite;
  Sprite LoadSprite;
  Sprite LoadHighlightSprite;
  Sprite QuickLoadSprite;
  Sprite QuickLoadHighlightSprite;
  Sprite TipsSprite;
  Sprite TipsHighlightSprite;
  Sprite LibrarySprite;
  Sprite LibraryHighlightSprite;
  Sprite EndingListSprite;
  Sprite EndingListHighlightSprite;
  Sprite ExitSprite;

  float PrimaryFadeInDuration{};
  float PrimaryFadeOutDuration{};
  float SecondaryFadeInDuration{};
  float SecondaryFadeOutDuration{};
  glm::vec2 CopyrightTextPos{};
  glm::vec2 MenuPos{};
  glm::vec2 ItemHighlightOffset{};
  float ItemPadding{};
  float ItemYBase{};
  float SecondaryFirstItemHighlightOffsetX{};
  float SecondarySecondItemHighlightOffsetX{};
  float SecondaryThirdItemHighlightOffsetX{};
  float ItemHighlightPointerY{};
  float TitleAnimationDurationIn{};
  float TitleAnimationDurationOut{};
  float ChoiceBlinkAnimationDurationIn{};
  float SlideItemsAnimationDurationIn{};
  float SlideItemsAnimationDurationOut{};
  float HighlightAnimationDurationIn{};
  float HighlightAnimationDurationOut{};
  uint32_t ExtraDisabledTint{};
  int TitleAnimationStartFrame{};
  int TitleAnimationFrameCount{};
  int TitleAnimationFileId{};

  int NewButtonId{};
  int LoadButtonId{};
  int QLoadButtonId{};
  int TipsButtonId{};
  int LibraryButtonId{};
  int EndingListButtonId{};
  int ConfigButtonId{};
  int HelpButtonId{};

  void ConfigureImpl();
};
}  // namespace CCLCC
}  // namespace Profile
}  // namespace Impacto