#pragma once

#include "../../../spritesheet.h"
#include <optional>
#include "../../../games/chlcc/titlemenu.h"

namespace Impacto {
namespace Profile {
namespace CHLCC {
namespace TitleMenu {

void Configure();

inline Sprite ExitSprite;
inline Sprite ExitHighlightSprite;

inline int LineNum;
int constexpr LineEntriesNumMax = 32;
inline Sprite LineSprites[LineEntriesNumMax];

inline Sprite BackgroundSprite;

inline Sprite DelusionADVUnderSprite;
inline Sprite DelusionADVSprite;
inline glm::vec2 DelusionADVPosition;
inline glm::vec2 DelusionADVPopoutOffset;

inline Sprite SeiraUnderSprite;
inline Sprite SeiraSprite;
inline glm::vec2 SeiraUnderPosition;
inline glm::vec2 SeiraPosition;
inline glm::vec2 SeiraPopoutOffset;

inline Sprite CHLogoSprite;
inline glm::vec2 CHLogoPosition;

inline Sprite LCCLogoUnderSprite;
inline glm::vec2 LCCLogoUnderPosition;

inline Sprite StarLogoSprite;
inline glm::vec2 StarLogoPosition;

inline Sprite CopyrightTextSprite;
inline glm::vec2 CopyrightTextPosition;

inline Sprite SpinningCircleSprite;
inline glm::vec2 SpinningCirclePosition;
inline float SpinningCircleAnimationDuration;
inline float SpinningCircleFlashingAnimationDuration;

inline Sprite ItemHighlightSprite;
inline Sprite ItemLoadHighlightedSprite;
inline Sprite SecondaryItemHighlightSprite;
inline glm::vec2 ItemHighlightOffset;
inline float ItemPadding;
inline float ItemYBase;
inline float ItemFadeInDuration;
inline float ItemFadeOutDuration;

inline float PrimaryFadeInDuration;
inline float PrimaryFadeOutDuration;

inline float SecondaryFadeInDuration;
inline float SecondaryFadeOutDuration;
inline float SecondaryItemX;
inline float SecondaryItemFadeInDuration;
inline float SecondaryItemFadeOutDuration;

inline Sprite ItemLoadQuickSprite;
inline Sprite ItemLoadSprite;
inline Sprite ItemLoadQuickHighlightedSprite;
inline float ItemLoadY;
inline float ItemLoadQuickY;
inline float ItemClearListY;
inline float ItemCGLibraryY;
inline float ItemSoundLibraryY;
inline float ItemMovieLibraryY;
inline float ItemTipsY;
inline float ItemTrophyY;
inline float ItemConfigY;
inline float ItemSystemSaveY;

inline float SecondaryItemHighlightX;
inline float SecondaryMenuPaddingY;
inline float SecondaryMenuLoadOffsetY;
inline float SecondaryMenuLineX;
inline float SecondaryMenuLoadLineY;
inline float SecondaryMenuLoadQuickLineY;
inline float SecondaryMenuExtraClearY;
inline float SecondaryMenuExtraCGY;
inline float SecondaryMenuExtraSoundY;
inline float SecondaryMenuExtraMovieY;
inline float SecondaryMenuExtraTipsY;
inline float SecondaryMenuExtraTrophyY;
inline float SecondaryMenuSystemConfigY;
inline float SecondaryMenuSystemSaveY;

inline Sprite IntroBackgroundSprite;

constexpr size_t IntroHighlightCount = 10;
inline std::array<Sprite, IntroHighlightCount> IntroHighlightSprites;
inline std::array<float, IntroHighlightCount> IntroHighlightPositions;
inline float IntroPanningAnimationDuration;
inline float IntroAfterPanningWaitDuration;

inline Sprite IntroExplodingStarSprite;
inline float IntroExplodingStarAnimationDistance;
inline float IntroExplodingStarAnimationDuration;
inline float IntroExplodingStarRotationAnimationDuration;

inline Sprite IntroBouncingStarSprite;
inline float IntroBouncingStarBaseYOffset;
inline float IntroStarBounceAnimationDuration;

inline Sprite IntroFallingStarSprite;
inline glm::vec2 IntroFallingStarsAnimationDirection;
inline float IntroFallingStarsAnimationDistance;
inline float IntroFallingStarsAnimationDuration;
inline float IntroFallingStarsRotationAnimationDuration;

inline float IntroCHLogoFadeAnimationStartY;
inline float IntroLogoFadeAnimationDuration;

constexpr size_t LCCLogoSpriteCount = 4;
constexpr std::array<size_t, 4> LCCLogoDrawOrder = {1, 2, 0, 3};
inline std::array<glm::vec2, LCCLogoSpriteCount> LCCLogoPositions;
inline std::array<Sprite, LCCLogoSpriteCount> LCCLogoSprites;
inline float IntroLCCLogoAnimationDuration;

inline Sprite IntroLogoStarHighlightSprite;
inline glm::vec2 IntroLogoStarHighlightPosition;
inline float IntroLogoStarHighlightAnimationDuration;

constexpr size_t IntroDelusionADVMaxSpriteCount = 7;
inline int IntroDelusionADVSpriteCount;
inline std::array<Sprite, IntroDelusionADVMaxSpriteCount>
    IntroDelusionADVSprites;
inline std::array<glm::vec2, IntroDelusionADVMaxSpriteCount>
    IntroDelusionADVPositions;
inline float IntroDelusionADVAnimationDuration;
inline float IntroDelusionADVHighlightAnimationDuration;

inline float IntroSeiraAnimationDuration;

inline glm::vec2 IntroLogoPopOutOffset;
inline float IntroLogoPopOutAnimationDuration;
inline float IntroLogoPopOutAnimationDelay;

inline float IntroCopyrightAnimationDuration;

inline int NewButtonId;
inline int PrimLoadButtonId;
inline int ExtraButtonId;
inline int SystemButtonId;
inline int LoadButtonId;
inline int QLoadButtonId;
inline int EndingListButtonId;
inline int CGButtonId;
inline int SoundButtonId;
inline int MovieButtonId;
inline int TipsButtonId;
inline int LockedTipsButtonId;
inline std::optional<int> ConfigButtonId;
inline std::optional<int> SystemSaveButtonId;
inline std::optional<int> TrophyButtonId;
inline std::optional<int> LockedTrophyButtonId;
inline std::optional<int> CostumeButtonId;
inline std::optional<int> HelpButtonId;
inline std::optional<int> ExitButtonId;

inline Sprite NormalCostumeSprite;
inline Sprite AnotherCostumeSprite;

inline int NewButtonSpriteId;
inline int PrimLoadButtonSpriteId;
inline int ExtraButtonSpriteId;
inline int SystemButtonSpriteId;
inline int LoadButtonSpriteId;
inline int QLoadButtonSpriteId;
inline int EndingListButtonSpriteId;
inline int CGButtonSpriteId;
inline int SoundButtonSpriteId;
inline int MovieButtonSpriteId;
inline int TipsButtonSpriteId;
inline std::optional<int> TrophyButtonSpriteId;
inline std::optional<int> CostumeButtonSpriteId;
inline std::optional<int> HelpButtonSpriteId;
}  // namespace TitleMenu
}  // namespace CHLCC
}  // namespace Profile
}  // namespace Impacto