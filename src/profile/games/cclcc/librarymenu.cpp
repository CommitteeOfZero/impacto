#include "librarymenu.h"
#include "../../profile_internal.h"
#include "../../../ui/ui.h"
#include "../../../games/cclcc/librarymenu.h"
#include "../../../text/text.h"
#include "../../../game.h"

namespace Impacto {
namespace Profile {
namespace CCLCC {

static std::vector<LibraryMenu::AlbumDataEntry> GetAlbumTbl() {
  std::vector<LibraryMenu::AlbumDataEntry> albumData;

  EnsurePushMemberOfType("AlbumTbl", LUA_TTABLE);
  ForEachProfileArray([&](uint32_t rowIndex) {
    AssertIs(LUA_TTABLE);
    LibraryMenu::AlbumDataEntry entry;
    ForEachProfileArray([&](uint32_t innerRowIndex) {
      switch (innerRowIndex) {
        case 0: {
          entry.PageNumber = EnsureGetArrayElement<uint8_t>();
        } break;
        case 1: {
          entry.IndexInPage = EnsureGetArrayElement<uint8_t>();
        } break;
        case 2: {
          ForEachProfileArray([&](uint32_t variantIndex) {
            Sprite thumbnail;
            thumbnail.Sheet = Sprites::Get().SpriteSheets.at("Album");
            ForEachProfileArray([&](uint32_t variantSpriteDataIndex) {
              switch (variantSpriteDataIndex) {
                case 0:
                  thumbnail.Bounds.X = EnsureGetArrayElement<float>() * 340 + 1;
                  break;
                case 1:
                  thumbnail.Bounds.Y = EnsureGetArrayElement<float>() * 197 + 1;
                  break;
                case 2:
                  thumbnail.Bounds.Width = EnsureGetArrayElement<float>();
                  break;
                case 3:
                  thumbnail.Bounds.Height = EnsureGetArrayElement<float>();
                  break;
              }
            });
            entry.ThumbnailSprites.push_back(thumbnail);
          });
        } break;
      }
    });
    albumData.push_back(entry);
  });
  Pop();
  return albumData;
}

void LibraryMenu::ConfigureImpl() {
  FadeInDuration = EnsureGetMember<float>("FadeInDuration");
  FadeOutDuration = EnsureGetMember<float>("FadeOutDuration");
  ButtonBlinkDuration = EnsureGetMember<float>("ButtonBlinkDuration");
  ButtonBlinkTintMinimum = EnsureGetMember<float>("ButtonBlinkTintMinimum");

  LibraryTransitionPositionOffset =
      EnsureGetMember<float>("LibraryTransitionPositionOffset");
  LibraryBackgroundSprite = EnsureGetMember<Sprite>("LibraryBackgroundSprite");
  LibraryBackgroundPosition =
      EnsureGetMember<glm::vec2>("LibraryBackgroundPosition");
  LibraryIndexSprite = EnsureGetMember<Sprite>("LibraryIndexSprite");
  LibraryIndexPosition = EnsureGetMember<glm::vec2>("LibraryIndexPosition");
  LibraryButtonGuidePosition =
      EnsureGetMember<glm::vec2>("LibraryButtonGuidePosition");

  auto drawType = EnsureGetMember<Game::DrawComponentType>("DrawType");

  SnapPhotoSpriteHover = EnsureGetMember<Sprite>("SnapPhotoSpriteHover");
  SnapPhotoSpriteSelect = EnsureGetMember<Sprite>("SnapPhotoSpriteSelect");
  SnapPhotoPos = EnsureGetMember<glm::vec2>("SnapPhotoPos");
  HitSongsSpriteHover = EnsureGetMember<Sprite>("HitSongsSpriteHover");
  HitSongsSpriteSelect = EnsureGetMember<Sprite>("HitSongsSpriteSelect");
  HitSongsPos = EnsureGetMember<glm::vec2>("HitSongsPos");
  LoveMovieSpriteHover = EnsureGetMember<Sprite>("LoveMovieSpriteHover");
  LoveMovieSpriteSelect = EnsureGetMember<Sprite>("LoveMovieSpriteSelect");
  LoveMoviePos = EnsureGetMember<glm::vec2>("LoveMoviePos");

  AlbumThumbDispPos =
      EnsureGetMember<std::vector<glm::vec2>>("AlbumThumbDispPos");
  AlbumData = GetAlbumTbl();
  AlbumThumbnailPinSprites =
      EnsureGetMember<std::vector<Sprite>>("AlbumThumbnailPinSprites");
  AlbumThumbnailThumbSprite =
      EnsureGetMember<Sprite>("AlbumThumbnailThumbSprite");
  AlbumPgChangeDuration = EnsureGetMember<float>("AlbumPgChangeDuration");
  AlbumItemFadeDuration = EnsureGetMember<float>("AlbumItemFadeDuration");
  AlbumThumbnailPinRemoveOffset =
      EnsureGetMember<glm::vec2>("AlbumThumbnailPinRemoveOffset");
  AlbumThumbnailThumbBlinkDuration =
      EnsureGetMember<float>("AlbumThumbnailThumbBlinkDuration");
  AlbumModeChangeDuration = EnsureGetMember<float>("AlbumModeChangeDuration");
  AlbumPageNumberPositions =
      EnsureGetMember<std::vector<glm::vec2>>("AlbumPageNumberPositions");
  AlbumPageNumberSprites =
      EnsureGetMember<std::vector<Sprite>>("AlbumPageNumberSprites");
  AlbumCameraPageIconSprite =
      EnsureGetMember<Sprite>("AlbumCameraPageIconSprite");
  AlbumCameraPageIconPosition =
      EnsureGetMember<glm::vec2>("AlbumCameraPageIconPosition");

  MusicItemsBackgroundRepeatHeight =
      EnsureGetMember<int>("MusicItemsBackgroundRepeatHeight");
  MusicItemsBackgroundSprite =
      EnsureGetMember<Sprite>("MusicItemsBackgroundSprite");
  MusicItemsOverlaySprite = EnsureGetMember<Sprite>("MusicItemsOverlaySprite");
  MusicRenderingBounds = EnsureGetMember<RectF>("MusicRenderingBounds");
  MusicHoverBounds = EnsureGetMember<RectF>("MusicHoverBounds");
  MusicPlayIds = EnsureGetMember<std::vector<uint8_t>>("MusicPlayIds");
  MusicBGMFlagIds = EnsureGetMember<std::vector<uint8_t>>("MusicBGMFlagIds");
  MusicStringTableId = EnsureGetMember<uint8_t>("MusicStringTableId");
  MusicStringLockedIndex = EnsureGetMember<int>("MusicStringLockedIndex");
  MusicTrackNameSize = EnsureGetMember<float>("MusicTrackNameSize");
  MusicTrackNameOffsetX = EnsureGetMember<int>("MusicTrackNameOffsetX");
  MusicTrackArtistSize = EnsureGetMember<int>("MusicTrackArtistSize");
  MusicTrackArtistOffsetX = EnsureGetMember<int>("MusicTrackArtistOffsetX");
  MusicTrackNumberOffsetX = EnsureGetMember<int>("MusicTrackNumberOffsetX");
  MusicButtonTextYOffset = EnsureGetMember<int>("MusicButtonTextYOffset");
  MusicButtonTextColor = EnsureGetMember<uint32_t>("MusicButtonTextColor");
  MusicButtonTextOutlineColor =
      EnsureGetMember<uint32_t>("MusicButtonTextOutlineColor");
  MusicButtonPlayingDispOffset =
      EnsureGetMember<glm::vec2>("MusicButtonPlayingDispOffset");
  MusicButtonBounds = EnsureGetMember<RectF>("MusicButtonBounds");
  MusicDirectionalHoldTime = EnsureGetMember<float>("MusicDirectionalHoldTime");
  MusicDirectionalFocusTimeInterval =
      EnsureGetMember<float>("MusicDirectionalFocusTimeInterval");
  MusicButtonHoverSprite = EnsureGetMember<Sprite>("MusicButtonHoverSprite");
  MusicButtonSelectSprite = EnsureGetMember<Sprite>("MusicButtonSelectSprite");
  MusicButtonPlayingSprite =
      EnsureGetMember<Sprite>("MusicButtonPlayingSprite");
  MusicNowPlayingNotificationSprite =
      EnsureGetMember<Sprite>("MusicNowPlayingNotificationSprite");

  MusicNowPlayingNotificationPos =
      EnsureGetMember<glm::vec2>("MusicNowPlayingNotificationPos");
  MusicNowPlayingNotificationFadeIn =
      EnsureGetMember<float>("MusicNowPlayingNotificationFadeIn");
  MusicNowPlayingNotificationFadeOut =
      EnsureGetMember<float>("MusicNowPlayingNotificationFadeOut");
  MusicNowPlayingNotificationTrackOffset =
      EnsureGetMember<glm::vec2>("MusicNowPlayingNotificationTrackOffset");
  MusicNowPlayingNotificationTrackFontSize =
      EnsureGetMember<int>("MusicNowPlayingNotificationTrackFontSize");
  MusicNowPlayingTextColor =
      EnsureGetMember<uint32_t>("MusicNowPlayingTextColor");
  MusicNowPlayingTextOutlineColor =
      EnsureGetMember<uint32_t>("MusicNowPlayingTextOutlineColor");
  GetMemberArray<Sprite>(
      std::span(MusicPlayingModeSprites.data(), MusicPlayingModeSprites.size()),
      "MusicPlayingModeSprites");
  GetMemberArray<RectF>(std::span(MusicPlayingModeDisplayBounds.data(),
                                  MusicPlayingModeDisplayBounds.size()),
                        "MusicPlayingModeDisplayBounds");

  MovieDiskSprites = EnsureGetMember<std::vector<Sprite>>("MovieDiskSprites");
  MovieDiskHighlightSprites =
      EnsureGetMember<std::vector<Sprite>>("MovieDiskHighlightSprites");
  MovieDiskDisplayPositions =
      EnsureGetMember<std::vector<glm::vec2>>("MovieDiskDisplayPositions");
  SubMenuFadeInDuration = EnsureGetMember<float>("SubMenuFadeInDuration");
  SubMenuFadeOutDuration = EnsureGetMember<float>("SubMenuFadeOutDuration");
  MovieDiskPlayIds = EnsureGetMember<std::vector<int>>("MovieDiskPlayIds");

  MovieExtraVideosEnabled =
      TryGetMember<bool>("MovieExtraVideosEnabled").value_or(false);
  if (MovieExtraVideosEnabled) {
    MovieDiskExtraOp = EnsureGetMember<Sprite>("MovieDiskExtraOp");
    MovieDiskExtraOpHighlight =
        EnsureGetMember<Sprite>("MovieDiskExtraOpHighlight");
    MovieDiskExtraOpPlayId = EnsureGetMember<int>("MovieDiskExtraOpPlayId");
  }

  LibraryMenuId = EnsureGetMember<int>("LibraryMenuId");

  AlbumMenuGuideSprite =
      EnsureGetMember<UI::ButtonPrompt>("AlbumMenuGuideSprite");
  AlbumMenuCGViewerGuideSprite =
      EnsureGetMember<UI::ButtonPrompt>("AlbumMenuCGViewerGuideSprite");
  MusicMenuGuideSprite =
      EnsureGetMember<UI::ButtonPrompt>("MusicMenuGuideSprite");
  MovieMenuGuideSprite =
      EnsureGetMember<UI::ButtonPrompt>("MovieMenuGuideSprite");
  GetAlbumTbl();

  UI::LibraryMenuPtr = new UI::CCLCC::LibraryMenu();
  UI::Menus[drawType].push_back(UI::LibraryMenuPtr);
  // Don't push library submenus to the main menus list, let library menu
  // handle it
  UI::AlbumMenuPtr = new UI::CCLCC::AlbumMenu();
  UI::MusicMenuPtr = new UI::CCLCC::MusicMenu();
  UI::MovieMenuPtr = new UI::CCLCC::MovieMenu();
}

}  // namespace CCLCC
}  // namespace Profile
}  // namespace Impacto