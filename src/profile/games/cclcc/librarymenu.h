#pragma once

#include "../../../spritesheet.h"
#include "../../../ui/buttonprompt.h"
#include <magic_enum/magic_enum.hpp>
#include <magic_enum/magic_enum_containers.hpp>
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CCLCC {
class LibraryMenu : public ProfileBase<LibraryMenu, ProfileId::CCLCC> {
 public:
  struct AlbumDataEntry {
    std::vector<Sprite> ThumbnailSprites;
    glm::vec2 Position{};
    uint8_t IndexInPage;
    uint8_t PageNumber;
  };

  enum class LibraryMenuPageType : int {
    Album,
    Sound,
    Movie,
  };
  enum class MusicMenuPlayingMode : int {
    RepeatOne,
    PlayAll,
    RepeatAll,
    Shuffle,
  };

  friend constexpr MusicMenuPlayingMode& operator++(
      MusicMenuPlayingMode& mode) {
    mode = static_cast<MusicMenuPlayingMode>(
        (+mode + 1) % magic_enum::enum_count<MusicMenuPlayingMode>());
    return mode;
  }

  Sprite LibraryBackgroundSprite;
  glm::vec2 LibraryBackgroundPosition{};
  Sprite LibraryIndexSprite;
  glm::vec2 LibraryIndexPosition{};
  glm::vec2 LibraryButtonGuidePosition{};
  float LibraryTransitionPositionOffset{};

  Sprite SnapPhotoSpriteHover;
  Sprite SnapPhotoSpriteSelect;
  glm::vec2 SnapPhotoPos{};
  Sprite HitSongsSpriteHover;
  Sprite HitSongsSpriteSelect;
  glm::vec2 HitSongsPos{};
  Sprite LoveMovieSpriteHover;
  Sprite LoveMovieSpriteSelect;
  glm::vec2 LoveMoviePos{};

  std::vector<glm::vec2> AlbumThumbDispPos;
  std::vector<AlbumDataEntry> AlbumData;
  std::vector<Sprite> AlbumThumbnailPinSprites;
  Sprite AlbumThumbnailThumbSprite;
  float AlbumItemFadeDuration{};
  float AlbumPgChangeDuration{};
  glm::vec2 AlbumThumbnailPinRemoveOffset{};
  float AlbumThumbnailThumbBlinkDuration{};
  float AlbumModeChangeDuration{};
  std::vector<glm::vec2> AlbumPageNumberPositions;
  std::vector<Sprite> AlbumPageNumberSprites;
  Sprite AlbumCameraPageIconSprite;
  glm::vec2 AlbumCameraPageIconPosition{};

  int MusicItemsBackgroundRepeatHeight{};
  Sprite MusicItemsBackgroundSprite;
  Sprite MusicItemsOverlaySprite;
  glm::vec2 MusicItemsOverlayPosition{};
  std::vector<uint8_t> MusicPlayIds;
  std::vector<uint8_t> MusicBGMFlagIds;
  RectF MusicRenderingBounds;
  RectF MusicHoverBounds;
  uint8_t MusicStringTableId{};
  int MusicStringLockedIndex{};
  float MusicTrackNameSize{};
  int MusicTrackNameOffsetX{};
  int MusicTrackArtistSize{};
  int MusicTrackArtistOffsetX{};
  int MusicTrackNumberOffsetX{};
  uint32_t MusicButtonTextColor{};
  uint32_t MusicButtonTextOutlineColor{};
  int MusicButtonTextYOffset{};
  glm::vec2 MusicButtonPlayingDispOffset{};
  float MusicDirectionalHoldTime{};
  float MusicDirectionalFocusTimeInterval{};
  RectF MusicButtonBounds;
  Sprite MusicButtonHoverSprite;
  Sprite MusicButtonSelectSprite;
  Sprite MusicButtonPlayingSprite;
  Sprite MusicNowPlayingNotificationSprite;
  glm::vec2 MusicNowPlayingNotificationPos{};
  float MusicNowPlayingNotificationFadeIn{};
  float MusicNowPlayingNotificationFadeOut{};
  glm::vec2 MusicNowPlayingNotificationTrackOffset{};
  int MusicNowPlayingNotificationTrackFontSize{};
  uint32_t MusicNowPlayingTextColor{};
  uint32_t MusicNowPlayingTextOutlineColor{};
  magic_enum::containers::array<MusicMenuPlayingMode, Sprite>
      MusicPlayingModeSprites;
  magic_enum::containers::array<MusicMenuPlayingMode, RectF>
      MusicPlayingModeDisplayBounds;

  std::vector<Sprite> MovieDiskSprites;
  std::vector<Sprite> MovieDiskHighlightSprites;
  std::vector<glm::vec2> MovieDiskDisplayPositions;
  std::vector<int> MovieDiskPlayIds;

  bool MovieExtraVideosEnabled{};
  Sprite MovieDiskExtraOp;
  Sprite MovieDiskExtraOpHighlight;
  int MovieDiskExtraOpPlayId{};
  int LibraryMenuId{};

  UI::ButtonPrompt AlbumMenuGuideSprite;
  UI::ButtonPrompt AlbumMenuCGViewerGuideSprite;
  UI::ButtonPrompt MusicMenuGuideSprite;
  UI::ButtonPrompt MovieMenuGuideSprite;

  float FadeInDuration{};
  float FadeOutDuration{};
  float SubMenuFadeInDuration{};
  float SubMenuFadeOutDuration{};
  float ButtonBlinkDuration{};
  float ButtonBlinkTintMinimum{};

  void ConfigureImpl();
};
}  // namespace CCLCC
}  // namespace Profile
}  // namespace Impacto