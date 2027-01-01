#pragma once

#include "../../../spritesheet.h"
#include "../../../ui/buttonprompt.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CHLCC {
class AlbumMenu : public ProfileBase<AlbumMenu, ProfileId::CHLCC> {
 public:
  uint32_t BackgroundColor{};
  Sprite CircleSprite;
  Sprite CGList;
  glm::vec2 CGListPosition{};
  Sprite PageCountLabel;
  glm::vec2 PageLabelPosition{};
  Sprite CGBox;
  glm::vec2 CGBoxTemplatePosition{};
  std::array<Sprite, 63> AlbumThumbnails;
  glm::vec2 ThumbnailTemplatePosition{};
  Sprite VariationUnlocked;
  Sprite VariationLocked;
  glm::vec2 VariationTemplateOffset{};
  Sprite LockedCG;
  glm::vec2 ThumbnailOffset{};
  Sprite ThumbnailHighlight;
  int32_t AlbumPages{};
  int32_t EntriesPerPage{};
  Sprite PageNums[10];
  glm::vec2 CurrentPageNumPos{};
  glm::vec2 MaxPageNumPos{};
  Sprite PageNumSeparatorSlash;
  glm::vec2 PageNumSeparatorSlashPos{};
  Sprite ReachablePageNums[10];
  UI::ButtonPrompt ButtonGuide;
  glm::vec2 ButtonGuidePos{};
  std::vector<Sprite> SelectDataSprites;
  std::vector<glm::vec2> SelectDataPos;
  Sprite AlbumMenuTitle;
  glm::vec2 AlbumMenuTitleRightPos{};
  glm::vec2 AlbumMenuTitleLeftPos{};
  float AlbumMenuTitleAngle{};
  UI::ButtonPrompt CgViewerButtonGuideVariation;
  UI::ButtonPrompt CgViewerButtonGuideNoVariation;
  glm::vec2 CgViewerButtonGuidePos{};
  glm::vec2 CgViewerButtonGuideNoVariationPos{};
  Sprite SelectionMarkerSprite;
  glm::vec2 SelectionMarkerRelativePos{};
  float CgFadeDuration{};

  void ConfigureImpl();
};
}  // namespace CHLCC
}  // namespace Profile
}  // namespace Impacto