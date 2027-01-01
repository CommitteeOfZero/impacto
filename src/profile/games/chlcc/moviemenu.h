#pragma once

#include "../../../spritesheet.h"
#include "../../../ui/buttonprompt.h"
#include "../../../spriteanimation.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CHLCC {
class MovieMenu : public ProfileBase<MovieMenu, ProfileId::CHLCC> {
 public:
  static int constexpr Movies = 10;

  uint32_t BackgroundColor{};
  Sprite CircleSprite;
  glm::vec2 MenuTitleTextRightPosition{};
  glm::vec2 MenuTitleTextLeftPosition{};
  float MenuTitleTextAngle{};
  Sprite MenuTitleText;
  SpriteAnimationDef SelectedMovieAnimation;
  Sprite SelectedMovieYellowDot;

  float SelectMovieFadeDuration{};
  std::vector<Sprite> SelectMovie;
  std::vector<glm::vec2> SelectMoviePos;
  glm::vec2 LabelPosition{};
  Sprite MovieLabel;
  Sprite MovieList;
  glm::vec2 BoxPositions[Movies]{};
  glm::vec2 ListPosition{};
  Sprite MovieBox;
  glm::vec2 ThumbnailPositions[Movies]{};
  Sprite MoviesThumbnails[Movies];
  Sprite LockedThumbnail;
  glm::vec2 ButtonPromptPosition{};
  UI::ButtonPrompt ButtonPromptSprite;

  bool MovieExtraVideosEnabled{};
  SpriteAnimationDef SelectedMovieExtraAnimation;
  Sprite MovieBoxExtra;
  Sprite MovieThumbnailExtraOp;
  Sprite MovieThumbnailExtraOp2;
  glm::vec2 MovieButtonExtraPromptPosition{};
  UI::ButtonPrompt MovieButtonExtraPrompt;

  void ConfigureImpl();
};
}  // namespace CHLCC
}  // namespace Profile
}  // namespace Impacto