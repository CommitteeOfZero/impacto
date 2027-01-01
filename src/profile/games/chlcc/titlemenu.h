#pragma once

#include "../../../spritesheet.h"
#include "../../../games/chlcc/titlemenu.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CHLCC {
class TitleMenu : public ProfileBase<TitleMenu, ProfileId::CHLCC> {
 public:
  void ConfigureImpl();

  Sprite ExitSprite;
  Sprite ExitHighlightSprite;

  int LineNum{};
  static int constexpr LineEntriesNumMax = 32;
  Sprite LineSprites[LineEntriesNumMax];

  Sprite BackgroundSprite;

  Sprite DelusionADVUnderSprite;
  Sprite DelusionADVSprite;
  glm::vec2 DelusionADVPosition{};
  glm::vec2 DelusionADVPopoutOffset{};

  Sprite SeiraUnderSprite;
  Sprite SeiraSprite;
  glm::vec2 SeiraUnderPosition{};
  glm::vec2 SeiraPosition{};
  glm::vec2 SeiraPopoutOffset{};

  Sprite CHLogoSprite;
  glm::vec2 CHLogoPosition{};

  Sprite LCCLogoUnderSprite;
  glm::vec2 LCCLogoUnderPosition{};

  Sprite StarLogoSprite;
  glm::vec2 StarLogoPosition{};

  Sprite CopyrightTextSprite;
  glm::vec2 CopyrightTextPosition{};

  Sprite SpinningCircleSprite;
  glm::vec2 SpinningCirclePosition{};
  float SpinningCircleAnimationDuration{};
  float SpinningCircleFlashingAnimationDuration{};

  Sprite ItemHighlightSprite;
  Sprite ItemLoadHighlightedSprite;
  Sprite SecondaryItemHighlightSprite;
  glm::vec2 ItemHighlightOffset{};
  float ItemPadding{};
  float ItemYBase{};
  float ItemFadeInDuration{};
  float ItemFadeOutDuration{};

  float PrimaryFadeInDuration{};
  float PrimaryFadeOutDuration{};

  float SecondaryFadeInDuration{};
  float SecondaryFadeOutDuration{};
  float SecondaryItemX{};
  float SecondaryItemFadeInDuration{};
  float SecondaryItemFadeOutDuration{};

  Sprite ItemLoadQuickSprite;
  Sprite ItemLoadSprite;
  Sprite ItemLoadQuickHighlightedSprite;
  float ItemLoadY{};
  float ItemLoadQuickY{};
  float ItemClearListY{};
  float ItemCGLibraryY{};
  float ItemSoundLibraryY{};
  float ItemMovieLibraryY{};
  float ItemTipsY{};
  float ItemTrophyY{};
  float ItemConfigY{};
  float ItemSystemSaveY{};

  float SecondaryItemHighlightX{};
  float SecondaryMenuPaddingY{};
  float SecondaryMenuLoadOffsetY{};
  float SecondaryMenuLineX{};
  float SecondaryMenuLoadLineY{};
  float SecondaryMenuLoadQuickLineY{};
  float SecondaryMenuExtraClearY{};
  float SecondaryMenuExtraCGY{};
  float SecondaryMenuExtraSoundY{};
  float SecondaryMenuExtraMovieY{};
  float SecondaryMenuExtraTipsY{};
  float SecondaryMenuExtraTrophyY{};
  float SecondaryMenuSystemConfigY{};
  float SecondaryMenuSystemSaveY{};

  Sprite IntroBackgroundSprite;

  static constexpr size_t IntroHighlightCount = 10;
  std::array<Sprite, IntroHighlightCount> IntroHighlightSprites;
  std::array<float, IntroHighlightCount> IntroHighlightPositions{};
  float IntroPanningAnimationDuration{};
  float IntroAfterPanningWaitDuration{};

  Sprite IntroExplodingStarSprite;
  float IntroExplodingStarAnimationDistance{};
  float IntroExplodingStarAnimationDuration{};
  float IntroExplodingStarRotationAnimationDuration{};

  Sprite IntroBouncingStarSprite;
  float IntroBouncingStarBaseYOffset{};
  float IntroStarBounceAnimationDuration{};

  Sprite IntroFallingStarSprite;
  glm::vec2 IntroFallingStarsAnimationDirection{};
  float IntroFallingStarsAnimationDistance{};
  float IntroFallingStarsAnimationDuration{};
  float IntroFallingStarsRotationAnimationDuration{};

  float IntroCHLogoFadeAnimationStartY{};
  float IntroLogoFadeAnimationDuration{};

  static constexpr size_t LCCLogoSpriteCount = 4;
  static constexpr std::array<size_t, 4> LCCLogoDrawOrder = {1, 2, 0, 3};
  std::array<glm::vec2, LCCLogoSpriteCount> LCCLogoPositions{};
  std::array<Sprite, LCCLogoSpriteCount> LCCLogoSprites;
  float IntroLCCLogoAnimationDuration{};

  Sprite IntroLogoStarHighlightSprite;
  glm::vec2 IntroLogoStarHighlightPosition{};
  float IntroLogoStarHighlightAnimationDuration{};

  static constexpr size_t IntroDelusionADVMaxSpriteCount = 7;
  int IntroDelusionADVSpriteCount{};
  std::array<Sprite, IntroDelusionADVMaxSpriteCount> IntroDelusionADVSprites;
  std::array<glm::vec2, IntroDelusionADVMaxSpriteCount>
      IntroDelusionADVPositions{};
  float IntroDelusionADVAnimationDuration{};
  float IntroDelusionADVHighlightAnimationDuration{};

  float IntroSeiraAnimationDuration{};

  glm::vec2 IntroLogoPopOutOffset{};
  float IntroLogoPopOutAnimationDuration{};
  float IntroLogoPopOutAnimationDelay{};

  float IntroCopyrightAnimationDuration{};
};
}  // namespace CHLCC
}  // namespace Profile
}  // namespace Impacto