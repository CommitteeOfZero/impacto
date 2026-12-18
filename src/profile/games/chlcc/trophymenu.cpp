#include "trophymenu.h"
#include "../../profile_internal.h"
#include "../../../log.h"

#include "../../ui/trophymenu.h"
#include "../../../game.h"
#include "../../../ui/ui.h"
#include "../../../games/chlcc/trophymenu.h"
#include "../../../data/achievementsystem.h"

namespace Impacto {
namespace Profile {
namespace CHLCC {
namespace TrophyMenu {

void Configure() {
  CircleSprite = EnsureGetMember<Sprite>("CircleSprite");
  BackgroundColor = EnsureGetMember<uint32_t>("BackgroundColor");
  MenuTitleTextRightPosition =
      EnsureGetMember<glm::vec2>("MenuTitleTextRightPos");
  MenuTitleTextLeftPosition =
      EnsureGetMember<glm::vec2>("MenuTitleTextLeftPos");
  MenuTitleTextAngle = EnsureGetMember<float>("MenuTitleTextAngle");
  MenuTitleText = EnsureGetMember<Sprite>("MenuTitleText");

  ButtonPromptPosition = EnsureGetMember<glm::vec2>("ButtonPromptPosition");
  ButtonPromptSprite = EnsureGetMember<UI::ButtonPrompt>("ButtonPromptSprite");

  PlatinumTrophySprite = EnsureGetMember<Sprite>("PlatinumTrophySprite");
  PlatinumTrophyPos = EnsureGetMember<glm::vec2>("PlatinumTrophyPos");
  GoldTrophySprite = EnsureGetMember<Sprite>("GoldTrophySprite");
  GoldTrophyPos = EnsureGetMember<glm::vec2>("GoldTrophyPos");
  SilverTrophySprite = EnsureGetMember<Sprite>("SilverTrophySprite");
  SilverTrophyPos = EnsureGetMember<glm::vec2>("SilverTrophyPos");
  BronzeTrophySprite = EnsureGetMember<Sprite>("BronzeTrophySprite");
  BronzeTrophyPos = EnsureGetMember<glm::vec2>("BronzeTrophyPos");

  RarityCountOffset = EnsureGetMember<glm::vec2>("RarityCountOffset");
  RarityCountFontSize = EnsureGetMember<float>("RarityCountFontSize");

  DefaultTrophyIconSprite = EnsureGetMember<Sprite>("DefaultTrophyIconSprite");
  TrophyEntryCardSprite = EnsureGetMember<Sprite>("TrophyEntryCardSprite");
  TrophyEntriesBorderSprite =
      EnsureGetMember<Sprite>("TrophyEntriesBorderSprite");
  TrophyPageCtBoxSprite = EnsureGetMember<Sprite>("TrophyPageCtBoxSprite");
  TrophyPageCtPos = EnsureGetMember<glm::vec2>("TrophyPageCtPos");

  EntriesPerPage = EnsureGetMember<size_t>("EntriesPerPage");
  FirstEntryPos = EnsureGetMember<glm::vec2>("FirstEntryPos");
  EntryHeight = EnsureGetMember<float>("EntryHeight");
  EntryCardOffset = EnsureGetMember<glm::vec2>("EntryCardOffset");
  EntryNameOffset = EnsureGetMember<glm::vec2>("EntryNameOffset");
  EntryNameFontSize = EnsureGetMember<float>("EntryNameFontSize");
  EntryDescriptionOffset = EnsureGetMember<glm::vec2>("EntryDescriptionOffset");
  EntryDescriptionFontSize = EnsureGetMember<float>("EntryDescriptionFontSize");
  EntryIconOffset = EnsureGetMember<glm::vec2>("EntryIconOffset");
  EntryRarityIconOffset = EnsureGetMember<glm::vec2>("EntryRarityIconOffset");
  EntryDefaultNameTextTableId =
      EnsureGetMember<uint32_t>("EntryDefaultNameTextTableId");
  EntryDefaultNameStringNum =
      EnsureGetMember<uint32_t>("EntryDefaultNameStringNum");
  EntryLockedTextColorIndex =
      EnsureGetMember<size_t>("EntryLockedTextColorIndex");

  CurrentPageNumPos = EnsureGetMember<glm::vec2>("CurrentPageNumPos");
  PageNumSeparatorSlash =
      EnsureGetMember<Sprite>("PageNumSeparatorSlashSprite");
  PageNumSeparatorPos = EnsureGetMember<glm::vec2>("PageNumSeparatorSlashPos");
  MaxPageNumPos = EnsureGetMember<glm::vec2>("MaxPageNumPos");
  GetMemberArray<Sprite>(std::span(PageNums.data(), std::ssize(PageNums)),
                         "PageNums");
  GetMemberArray<Sprite>(
      std::span(ReachablePageNums.data(), std::ssize(ReachablePageNums)),
      "ReachablePageNums");

  TrophyCountHintTextTableId =
      EnsureGetMember<uint32_t>("TrophyCountHintTextTableId");
  TrophyCountHintStringNum =
      EnsureGetMember<uint32_t>("TrophyCountHintStringNum");
  TrophyCountHintLabelPos =
      EnsureGetMember<glm::vec2>("TrophyCountHintLabelPos");
  TrophyCountLabelOffset = EnsureGetMember<glm::vec2>("TrophyCountLabelOffset");
  TrophyCountFontSize = EnsureGetMember<float>("TrophyCountFontSize");

  auto drawType = EnsureGetMember<Game::DrawComponentType>("DrawType");

  assert(MaxTrophyPages * EntriesPerPage >=
         AchievementSystem::Implementation->GetAchievementCount());

  UI::TrophyMenuPtr = new UI::CHLCC::TrophyMenu();
  UI::Menus[drawType].push_back(UI::TrophyMenuPtr);
}

}  // namespace TrophyMenu
}  // namespace CHLCC
}  // namespace Profile
}  // namespace Impacto
