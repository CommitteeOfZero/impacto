#pragma once

#include "../../../spritesheet.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace MO6TW {
class ClearListMenu : public ProfileBase<ClearListMenu, ProfileId::MO6TW> {
 public:
  Sprite BackgroundSprite;
  Sprite WindowSprite;
  glm::vec2 WindowPosition{};
  Sprite WindowSpritePartLeft;
  Sprite WindowSpritePartRight;
  float FontSize{};
  int SeparatorTable{};
  int SeparatorEntry{};

  glm::vec2 LabelPosition{};
  Sprite ClearListLabel;
  glm::vec2 EndingsLabelPosition{};
  Sprite EndingsLabel;
  glm::vec2 EndingCountPosition{};
  glm::vec2 ScenesLabelPosition{};
  Sprite ScenesLabel;
  glm::vec2 SceneCountPosition{};
  glm::vec2 CompletionLabelPosition{};
  Sprite CompletionLabel;
  glm::vec2 CompletionPosition{};
  glm::vec2 AlbumLabelPosition{};
  Sprite AlbumLabel;
  glm::vec2 AlbumCountPosition{};
  glm::vec2 PlayTimeLabelPosition{};
  Sprite PlayTimeLabel;
  int PlayTimeTextTable{};
  int PlayTimeSecondsTextEntry{};
  int PlayTimeMinutesTextEntry{};
  int PlayTimeHoursTextEntry{};
  glm::vec2 PlayTimeSecondsTextPosition{};
  glm::vec2 PlayTimeMinutesTextPosition{};
  glm::vec2 PlayTimeHoursTextPosition{};
  glm::vec2 PlayTimeSecondsPosition{};
  glm::vec2 PlayTimeMinutesPosition{};
  glm::vec2 PlayTimeHoursPosition{};
  int ClearListColorIndex{};
  Sprite ClearListTextBackground;
  glm::vec2 ClearListTextBGOffset{};

  Sprite EndingListLabel;
  int EndingCount{};
  glm::vec2 EndingsListNumberInitialPosition{};
  glm::vec2 EndingsListTextInitialPosition{};
  glm::vec2 EndingsListTextMargin{};
  float EndingsListTextFontSize{};
  int EndingsListTextLockedTable{};
  int EndingsListTextLockedEntry{};
  int EndingsListTextTable{};
  int EndingsListTextColorIndex{};

  Sprite SceneTitleLabel;
  int SceneCount{};
  glm::vec2 SceneListNumberInitialPosition{};
  glm::vec2 SceneListTextInitialPosition{};
  glm::vec2 SceneListTextMargin{};
  float SceneListFontSize{};
  int SceneListTextTable{};
  RectF SceneTitleItemsRenderingBounds;
  int SceneListColorIndex{};
  int SceneTitleLockedTable{};
  int SceneTitleLockedEntry{};
  float SceneTitleItemsWidth{};
  float ScrollbarStart{};
  float ScrollAreaHeight{};
  Sprite ScrollbarTrack;
  Sprite ScrollbarThumb;
  glm::vec2 ScrollbarPosition{};

  Sprite ArrowLeft;
  glm::vec2 ArrowLeftPosition{};
  Sprite ArrowRight;
  glm::vec2 ArrowRightPosition{};

  float ArrowsAnimationDuration{};
  float FadeInDuration{};
  float FadeOutDuration{};

  void ConfigureImpl();
};
}  // namespace MO6TW
}  // namespace Profile
}  // namespace Impacto