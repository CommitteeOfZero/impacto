#pragma once

#include "../../../spritesheet.h"
#include "../../../ui/buttonprompt.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CHLCC {
class MusicMenu : public ProfileBase<MusicMenu, ProfileId::CHLCC> {
 public:
  static int constexpr Endings = 8;
  static int constexpr MusicTrackCount = 45;
  static int constexpr VisibleItemsPerPage = 16;
  static int constexpr SelectableItemsPerPage = 15;

  uint32_t BackgroundColor{};
  Sprite CircleSprite;
  Sprite TrackTree;
  glm::vec2 TrackTreePos{};
  glm::vec2 TrackButtonPosTemplate{};
  glm::vec2 TrackNameOffset{};
  glm::vec2 ArtistOffset{};
  glm::vec2 TrackOffset{};
  Sprite TrackHighlight;
  glm::vec2 TrackNumRelativePos{};
  glm::vec2 PlaymodeRepeatPos{};
  glm::vec2 PlaymodeAllPos{};
  Sprite PlaymodeRepeat;
  Sprite PlaymodeAll;
  Sprite PlaymodeRepeatHighlight;
  Sprite PlaymodeAllHighlight;
  Sprite NowPlaying;
  glm::vec2 NowPlayingPos{};
  float NowPlayingAnimationDuration{};
  glm::vec2 PlayingTrackOffset{};
  glm::vec2 PlayingTrackArtistOffset{};
  Sprite SoundLibraryTitle;
  glm::vec2 SoundLibraryTitleLeftPos{};
  glm::vec2 SoundLibraryTitleRightPos{};
  float SoundLibraryTitleAngle{};
  Sprite HighlightStar;
  glm::vec2 HighlightStarRelativePos{};
  std::array<int, MusicTrackCount> Playlist{};
  std::vector<Sprite> SelectSoundSprites;
  std::vector<glm::vec2> SelectSoundPos;
  glm::vec2 ButtonPromptPosition{};
  UI::ButtonPrompt ButtonPromptSprite;
  Sprite ScrollThumbSprite;
  glm::vec2 ScrollbarPosition{};
  glm::vec2 ScrollTrackBounds{};
  RectF TrackListBounds;
  int AyaseEndingBgmId{};
  int NormalEndingBgmId{};
  std::vector<int> PresetBgmFlags;
  std::vector<int> DstBgmPairedFlag;
  std::vector<int> SrcBgmPairedFlag;

  void ConfigureImpl();
};
}  // namespace CHLCC
}  // namespace Profile
}  // namespace Impacto