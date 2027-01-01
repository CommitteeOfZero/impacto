#pragma once

#include "../../../spritesheet.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace MO6TW {
class MusicMenu : public ProfileBase<MusicMenu, ProfileId::MO6TW> {
 public:
  static int constexpr MusicTrackCount = 39;
  static int constexpr MusicPlaybackModeLabelCount = 4;
  static int constexpr TimerCharCount = 11;

  void ConfigureImpl();

  Sprite BackgroundSprite;

  Sprite Thumbnails[MusicTrackCount];
  glm::vec2 ThumbnailPosition{};
  Sprite ItemsWindow;
  glm::vec2 ItemsWindowPosition{};
  RectF ItemsWindowRenderingBounds;
  glm::vec2 MusicListMargin{};
  glm::vec2 MusicListInitialPosition{};
  Sprite PlaybackWindow;
  glm::vec2 PlaybackWindowPosition{};
  Sprite PlaybackModeLabels[MusicPlaybackModeLabelCount];
  glm::vec2 PlaybackModeLabelPosition{};
  glm::vec2 CurrentlyPlayingLabelPosition{};
  Sprite ItemNames[MusicTrackCount];
  glm::vec2 ItemNameHighlightOffset{};
  Sprite LockedItem;
  Sprite ScrollbarThumb;
  Sprite ScrollbarTrack;
  glm::vec2 ScrollbarPosition{};
  float ScrollbarStart{};
  int Playlist[MusicTrackCount]{};
  Sprite TimerChars[TimerCharCount];
  glm::vec2 TimerInitialPosition{};
  glm::vec2 TimerMargin{};

  float FadeInDuration{};
  float FadeOutDuration{};
};
}  // namespace MO6TW
}  // namespace Profile
}  // namespace Impacto