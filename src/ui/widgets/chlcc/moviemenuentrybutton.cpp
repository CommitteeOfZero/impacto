#include "moviemenuentrybutton.h"

#include "../../../renderer/renderer.h"
#include "../../../profile/games/chlcc/moviemenu.h"
#include "../../../games/chlcc/moviemenu.h"
#include "../../../profile/scriptvars.h"

namespace Impacto {
namespace UI {
namespace Widgets {
namespace CHLCC {

using namespace Impacto::Profile::ScriptVars;

MovieMenuEntryButton::MovieMenuEntryButton(int id, Sprite const& movieThumbnail,
                                           Sprite const& lockedMovieThumbnail,
                                           glm::vec2 thumbnailPos,
                                           glm::vec2 boxPos,
                                           bool& isMovieExtraMode)
    : MovieBoxAnim(Profile::CHLCC::MovieMenu::Get()
                       .SelectedMovieAnimation.Instantiate()),
      MovieBoxAnimExtra(Profile::CHLCC::MovieMenu::Get()
                            .SelectedMovieExtraAnimation.Instantiate()),
      IsExtraMovieModeOn(isMovieExtraMode) {
  Id = id;
  NormalSprite = movieThumbnail;
  DisabledSprite = lockedMovieThumbnail;
  Enabled = true;
  Bounds = RectF(boxPos.x, boxPos.y,
                 Profile::CHLCC::MovieMenu::Get().MovieBox.ScaledWidth(),
                 Profile::CHLCC::MovieMenu::Get().MovieBox.ScaledHeight());

  MovieBoxAnim.Direction = AnimationDirection::In;
  MovieBoxAnim.LoopMode = AnimationLoopMode::Loop;
  MovieBoxAnim.StartIn();

  MovieBoxAnimExtra.Direction = AnimationDirection::In;
  MovieBoxAnimExtra.LoopMode = AnimationLoopMode::Loop;
  MovieBoxAnimExtra.StartIn();
}

void MovieMenuEntryButton::Update(float dt) {
  Button::Update(dt);
  MovieBoxAnim.Update(dt);
  MovieBoxAnimExtra.Update(dt);
}

void MovieMenuEntryButton::Render() {
  const auto& movieMenu = Profile::CHLCC::MovieMenu::Get();
  if (HasFocus) {
    // Make MovieBoxAnimExtra Jade Green when in ExtraMovieMode
    Renderer->DrawSprite(IsExtraMovieModeOn ? MovieBoxAnimExtra.CurrentSprite()
                                            : MovieBoxAnim.CurrentSprite(),
                         Bounds);
    Renderer->DrawSprite(movieMenu.SelectedMovieYellowDot,
                         glm::vec2(Bounds.X - 7, Bounds.Y + 53));
  } else {
    // Make MovieBox Jade Green when in ExtraMovieMode
    Renderer->DrawSprite(
        IsExtraMovieModeOn ? movieMenu.MovieBoxExtra : movieMenu.MovieBox,
        Bounds);
  }
  if (!IsLocked) {
    // Have a new thumbnail for the PSP OP
    if (IsExtraMovieModeOn && Id == 0) {
      Renderer->DrawSprite(movieMenu.MovieThumbnailExtraOp,
                           glm::vec2(Bounds.X + 20, Bounds.Y + 16), Tint);
    } else if (IsExtraMovieModeOn && Id == 1) {
      Renderer->DrawSprite(movieMenu.MovieThumbnailExtraOp2,
                           glm::vec2(Bounds.X + 20, Bounds.Y + 16), Tint);
    } else {
      Renderer->DrawSprite(NormalSprite,
                           glm::vec2(Bounds.X + 20, Bounds.Y + 16), Tint);
    }
  } else {
    Renderer->DrawSprite(DisabledSprite,
                         glm::vec2(Bounds.X + 20, Bounds.Y + 16), Tint);
  }
}

}  // namespace CHLCC
}  // namespace Widgets
}  // namespace UI
}  // namespace Impacto