#pragma once

#include "../../../spritesheet.h"
#include "../../../ui/buttonprompt.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CHLCC {
class TrophyMenu : public ProfileBase<TrophyMenu, ProfileId::CHLCC> {
 public:
  static int constexpr MaxTrophyPages = 9;

  uint32_t BackgroundColor{};
  Sprite CircleSprite;

  glm::vec2 MenuTitleTextRightPosition{};
  glm::vec2 MenuTitleTextLeftPosition{};
  float MenuTitleTextAngle{};
  Sprite MenuTitleText;

  glm::vec2 ButtonPromptPosition{};
  UI::ButtonPrompt ButtonPromptSprite;

  Sprite PlatinumTrophySprite;
  glm::vec2 PlatinumTrophyPos{};
  Sprite GoldTrophySprite;
  glm::vec2 GoldTrophyPos{};
  Sprite SilverTrophySprite;
  glm::vec2 SilverTrophyPos{};
  Sprite BronzeTrophySprite;
  glm::vec2 BronzeTrophyPos{};

  glm::vec2 RarityCountOffset{};
  float RarityCountFontSize{};

  Sprite DefaultTrophyIconSprite;
  Sprite TrophyEntryCardSprite;
  Sprite TrophyEntriesBorderSprite;
  Sprite TrophyPageCtBoxSprite;
  glm::vec2 TrophyPageCtPos{};

  size_t EntriesPerPage{};
  glm::vec2 FirstEntryPos{};
  float EntryHeight{};
  glm::vec2 EntryCardOffset{};
  glm::vec2 EntryNameOffset{};
  float EntryNameFontSize{};
  glm::vec2 EntryDescriptionOffset{};
  float EntryDescriptionFontSize{};
  glm::vec2 EntryIconOffset{};
  glm::vec2 EntryRarityIconOffset{};
  uint32_t EntryDefaultNameTextTableId{};
  uint32_t EntryDefaultNameStringNum{};
  size_t EntryLockedTextColorIndex{};

  glm::vec2 CurrentPageNumPos{};
  Sprite PageNumSeparatorSlash;
  glm::vec2 PageNumSeparatorPos{};
  glm::vec2 MaxPageNumPos{};
  std::array<Sprite, 10> PageNums;
  std::array<Sprite, 10> ReachablePageNums;

  uint32_t TrophyCountHintTextTableId{};
  uint32_t TrophyCountHintStringNum{};
  glm::vec2 TrophyCountHintLabelPos{};
  glm::vec2 TrophyCountLabelOffset{};
  float TrophyCountFontSize{};

  void ConfigureImpl();
};
}  // namespace CHLCC
}  // namespace Profile
}  // namespace Impacto