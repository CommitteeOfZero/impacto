#include <ranges>

#include "albummenu.h"
#include "../../profile/games/cclcc/librarymenu.h"
#include "../../data/savesystem.h"
#include "../../vm/interface/input.h"
#include "../../inputsystem.h"
#include "../../profile/scriptvars.h"
#include "../../profile/data/savesystem.h"
#include "../../profile/game.h"
#include "../../background2d.h"
#include "../../audio/audiosystem.h"

using namespace Impacto::Profile::ScriptVars;
namespace Impacto::UI::CCLCC {

void AlbumMenu::SetThumbnailDirections() {
  // Next
  static constexpr uint8_t grid[][4][4] = {
      {{0x09, 0x0B, 0x63, 0x63},
       {0x04, 0x05, 0x06, 0x63},
       {0x03, 0x07, 0x63, 0x63},
       {0x01, 0x05, 0x0A, 0x63}},
      {{0x0A, 0x09, 0x0B, 0x63},
       {0x05, 0x04, 0x06, 0x63},
       {0x00, 0x04, 0x08, 0x09},
       {0x02, 0x06, 0x0B, 0x63}},
      {{0x0B, 0x09, 0x63, 0x63},
       {0x06, 0x05, 0x04, 0x63},
       {0x01, 0x05, 0x0A, 0x63},
       {0x03, 0x07, 0x63, 0x63}},
      {{0x0B, 0x09, 0x63, 0x63},
       {0x06, 0x05, 0x04, 0x63},
       {0x02, 0x06, 0x0B, 0x63},
       {0x00, 0x04, 0x08, 0x09}},
      {{0x00, 0x01, 0x02, 0x03},
       {0x08, 0x0A, 0x07, 0x63},
       {0x03, 0x07, 0x63, 0x63},
       {0x05, 0x01, 0x0A, 0x63}},
      {{0x01, 0x00, 0x02, 0x03},
       {0x0A, 0x08, 0x07, 0x63},
       {0x04, 0x08, 0x00, 0x09},
       {0x06, 0x02, 0x0B, 0x63}},
      {{0x02, 0x03, 0x01, 0x00},
       {0x07, 0x0A, 0x08, 0x63},
       {0x05, 0x01, 0x0A, 0x63},
       {0x03, 0x07, 0x63, 0x63}},
      {{0x06, 0x05, 0x04, 0x63},
       {0x0B, 0x09, 0x63, 0x63},
       {0x0B, 0x06, 0x02, 0x63},
       {0x08, 0x09, 0x04, 0x00}},
      {{0x04, 0x05, 0x06, 0x63},
       {0x09, 0x0B, 0x63, 0x63},
       {0x07, 0x03, 0x63, 0x63},
       {0x0A, 0x05, 0x01, 0x63}},
      {{0x08, 0x0A, 0x07, 0x63},
       {0x00, 0x01, 0x02, 0x03},
       {0x07, 0x03, 0x63, 0x63},
       {0x0A, 0x05, 0x01, 0x63}},
      {{0x05, 0x01, 0x63, 0x63},
       {0x01, 0x05, 0x63, 0x63},
       {0x08, 0x09, 0x04, 0x00},
       {0x0B, 0x06, 0x02, 0x63}},
      {{0x07, 0x0A, 0x08, 0x63},
       {0x02, 0x03, 0x01, 0x00},
       {0x0A, 0x05, 0x01, 0x63},
       {0x07, 0x03, 0x63, 0x63}},
  };
  enum GridDirection {
    UP = 0,
    DOWN = 1,
    LEFT = 2,
    RIGHT = 3,
  };
  const auto convertDirection = [](FocusDirection dir) {
    switch (dir) {
      case FDIR_UP:
        return UP;
      case FDIR_DOWN:
        return DOWN;
      case FDIR_LEFT:
        return LEFT;
      case FDIR_RIGHT:
        return RIGHT;
    }
    ImpLog(LogLevel::Fatal, LogChannel::General,
           "Invalid FocusDirection value: {}", static_cast<int>(dir));
    exit(1);
  };

  for (auto& page : ThumbnailPages) {
    for (auto& thumbnail : page) {
      if (!thumbnail) continue;
      const auto setFocusDirection = [&](FocusDirection dir) {
        uint8_t compareId = thumbnail->GridId;
        for (int i = 0; i < 4; ++i) {
          const int directionIndex = convertDirection(dir);
          for (int j = 0; j < 4; ++j) {
            uint8_t nextGridId = grid[compareId][directionIndex][j];
            if (nextGridId == 99 || nextGridId == compareId) break;
            if (page.size() <= nextGridId || !page[nextGridId]) continue;
            if (!page[nextGridId]->Variants.empty()) {
              thumbnail->SetFocus(page[nextGridId], dir);
              return;
            }
          }
          // Move to the next compareId in this direction to try another chain
          compareId = grid[compareId][directionIndex][0];  // chain traversal
        }
      };
      setFocusDirection(FDIR_UP);
      setFocusDirection(FDIR_DOWN);
      setFocusDirection(FDIR_LEFT);
      setFocusDirection(FDIR_RIGHT);
    }
  }
}

AlbumThumbnail::AlbumThumbnail(int id, uint8_t gridId,
                               glm::vec2 gridDispPosition,
                               AlbumMenu const& albumMenu)
    : Widgets::Button(),
      GridPos(gridDispPosition),
      GridId(gridId),
      Menu(albumMenu) {
  Id = id;
  IndexInPage = Profile::CCLCC::LibraryMenu::Get().AlbumData[id].IndexInPage;
  Page = Profile::CCLCC::LibraryMenu::Get().AlbumData[id].PageNumber;
};

void AlbumThumbnail::UpdateInput(float dt) {
  if (Menu.ActivePage == Page) {
    Button::UpdateInput(dt);
  }
}

void AlbumThumbnail::Update(float dt) {
  Button::Update(dt);
  if (Menu.AlbumPgChangeAnimation.IsPlaying() ||
      Menu.AlbumModeChangeAnimation.IsPlaying()) {
    return;
  }
  if (State == DisplayState::Showing) {
    if (Menu.AlbumPgChangeAnimation.Progress == 0.0f ||
        Menu.AlbumModeChangeAnimation.Progress == 0.0f) {
      State = DisplayState::Shown;
    }
  } else if (State == DisplayState::Hiding) {
    if (Menu.AlbumPgChangeAnimation.Progress == 1.0f ||
        Menu.AlbumModeChangeAnimation.Progress == 1.0f) {
      State = DisplayState::Hidden;
    }
  }
}

void AlbumThumbnail::Show() {
  if (State == DisplayState::Hidden && Menu.ActivePage == Page) {
    State = DisplayState::Showing;
  }
}

void AlbumThumbnail::Hide() {
  if (State == DisplayState::Shown) {
    State = DisplayState::Hiding;
    HasFocus = false;
    Hovered = false;
  }
}

void AlbumThumbnail::Render() {
  if (State == DisplayState::Hidden) return;

  // 0 = default, 1 = faded and zoomed
  const float animProgress = [this]() {
    const bool isClickedThumbnail =
        Menu.CGViewer && &Menu.CGViewer->ClickedThumbnail.get() == this;
    constexpr static float frameTime = 1 / 60.0f;
    const auto& libraryMenu = Profile::CCLCC::LibraryMenu::Get();
    if (Menu.AlbumPgChangeAnimation.IsPlaying()) {
      const float itemDuration = libraryMenu.AlbumItemFadeDuration / 2;
      const float changeTime = Menu.AlbumPgChangeAnimation.Progress *
                               libraryMenu.AlbumPgChangeDuration;
      const int revId = static_cast<int>(
          Menu.ThumbnailPages[Menu.ActivePage].size() - GridId - 1);
      const float staggerTime = libraryMenu.AlbumPgChangeDuration -
                                (revId * frameTime + itemDuration);
      return std::clamp(changeTime - staggerTime, 0.0f, itemDuration) /
             itemDuration;
    } else if (isClickedThumbnail &&
               (Menu.AlbumModeChangeAnimation.IsPlaying() ||
                Menu.AlbumModeChangeAnimation.IsIn())) {
      float changeTime = Menu.AlbumModeChangeAnimation.Progress *
                         libraryMenu.AlbumModeChangeDuration;

      if (changeTime < libraryMenu.AlbumItemFadeDuration)  // Delay portion
        return 0.0f;
      else {  // Fade portion
        return (changeTime - libraryMenu.AlbumItemFadeDuration) /
               libraryMenu.AlbumItemFadeDuration;
      }
    }

    return 0.0f;
  }();

  glm::vec4 tint = Tint;
  tint.a *= (1.0f - animProgress);
  if (tint.a <= 0.0f) return;
  const auto& libraryMenu = Profile::CCLCC::LibraryMenu::Get();
  if (Enabled) {
    for (const auto& spriteInfo : Variants) {
      Sprite thumbnailSprite = spriteInfo.ThumbnailSprite;
      thumbnailSprite.Bounds += glm::vec2{1.0f, 1.0f};
      thumbnailSprite.Bounds.SetSize(thumbnailSprite.Bounds.GetSize() -
                                     glm::vec2{2.0f, 2.0f});
      const glm::vec2 picTopLeft =
          GridPos - glm::vec2(thumbnailSprite.Bounds.Width / 2, 0);
      const float scaleFactor = animProgress + 1.0f;

      float angle = ScrWorkAngleToRad(spriteInfo.Angle);
      if (angle < std::numbers::pi_v<float>)
        angle *= (1.0f - animProgress);
      else {
        angle =
            glm::mix(-angle, 2.0f * std::numbers::pi_v<float>, animProgress);
      }
      const auto matrix =
          TransformationMatrix(spriteInfo.Origin, {scaleFactor, scaleFactor},
                               spriteInfo.Origin, angle, picTopLeft);
      Renderer->DrawSprite(thumbnailSprite, matrix, tint);
    }
    if (HasFocus && Menu.AlbumPgChangeAnimation.IsOut() &&
        Menu.AlbumModeChangeAnimation.IsOut()) {
      const glm::vec2 thumbTopLeft =
          GridPos -
          glm::vec2(libraryMenu.AlbumThumbnailThumbSprite.Bounds.Width / 2, 0);
      glm::vec4 thumbTint = RgbIntToFloat(
          0x10101 * (uint32_t)(0xFF * Menu.ThumbnailThumbBlink.Progress),
          tint.a);
      Renderer->DrawSprite(libraryMenu.AlbumThumbnailThumbSprite, thumbTopLeft,
                           thumbTint);
    }
  }
  const auto& pinSprite = libraryMenu.AlbumThumbnailPinSprites[IndexInPage];
  const glm::vec2 pinOffset =
      animProgress * libraryMenu.AlbumThumbnailPinRemoveOffset;
  const glm::vec2 pinTopLeft =
      GridPos - glm::vec2(pinSprite.Bounds.Width / 2, 0) - pinOffset;
  Renderer->DrawSprite(pinSprite, pinTopLeft, tint);
}

AlbumMenu::AlbumMenu() : LibrarySubmenu() {
  AlbumPgChangeAnimation.SetDuration(
      Profile::CCLCC::LibraryMenu::Get().AlbumPgChangeDuration);
  ThumbnailThumbBlink.SetDuration(
      Profile::CCLCC::LibraryMenu::Get().AlbumThumbnailThumbBlinkDuration);
  AlbumModeChangeAnimation.SetDuration(
      Profile::CCLCC::LibraryMenu::Get().AlbumModeChangeDuration);
  ThumbnailThumbBlink.LoopMode = AnimationLoopMode::ReverseDirection;
}

void AlbumMenu::Init() {
  CurrentlyFocusedElement = nullptr;
  MainItems.Clear();
  ThumbnailPages.clear();
  int i = 0;
  const auto getMainAngle = [](int itemIndex) {
    switch (itemIndex) {
      case 0:
      case 6:
      case 7:
        return CALCrnd(910);

      case 1:
      case 2:
      case 4:
      case 8:
      case 9:
      case 10:
        return CALCrnd(1820) - 910;
      case 3:
      case 5:

        return 65536 - CALCrnd(910);
      default:  // yes, the 12th item will always have no angle
        return 0;
    }
  };
  size_t index = 0;
  for (const auto& thumbnailEntry :
       Profile::CCLCC::LibraryMenu::Get().AlbumData) {
    uint8_t itemCountInPage = 0;
    if (ThumbnailPages.size() <= thumbnailEntry.PageNumber) {
      ThumbnailPages.resize(thumbnailEntry.PageNumber + 1, {});
      itemCountInPage = 0;
    }
    auto& page = ThumbnailPages[thumbnailEntry.PageNumber];
    const glm::vec2 gridDispPosition =
        Profile::CCLCC::LibraryMenu::Get()
            .AlbumThumbDispPos[thumbnailEntry.IndexInPage];
    auto* thumbnailWidget = new AlbumThumbnail(i++, thumbnailEntry.IndexInPage,
                                               gridDispPosition, *this);
    thumbnailWidget->OnClickHandler = [this, thumbnailWidget,
                                       index](Widgets::Button*) {
      CGViewer.emplace(*thumbnailWidget);

      const int bufId = CGViewer->ViewBufId[1] ? 2 : 1;
      ScrWork[SW_ALBUM_LOADFILE] =
          Profile::SaveSystem::Get().AlbumData[index][0][0];
      ScrWork[SW_ALBUM_LOADBUF] = bufId;
      SetFlag(SF_ALBUMLOAD, 1);
      SetFlag(SF_ALBUMLOAD_COMPLETE, 0);
      CGViewer->ActiveThumbnailIndex = static_cast<int>(index);
      CGViewer->ActiveVariantIndex = 0;
      CGViewer->PageSwapAnimation.SetDuration(
          Profile::CCLCC::LibraryMenu::Get().AlbumItemFadeDuration);
      CGViewer->TransitionDuration.SetDuration(
          Profile::CCLCC::LibraryMenu::Get().AlbumItemFadeDuration);
      IsFocused = false;
      AlbumModeChangeAnimation.StartIn();
      Audio::PlayInGroup(Audio::ACG_SE, "sysse", 2, false, 0);
    };
    const int mainAngle = getMainAngle(itemCountInPage);
    int variantAngleOffset = 0;
    RectF maxBounds;
    thumbnailWidget->IsLocked = true;
    size_t variantIndex = 0;
    for (const auto& sprite :
         thumbnailEntry.ThumbnailSprites | std::views::reverse) {
      if (SaveSystem::GetEVVariationIsUnlocked(index, variantIndex++))
        thumbnailWidget->IsLocked = false;
      else
        continue;

      variantAngleOffset += 546 + CALCrnd(182);
      const glm::vec2 origin = {(sprite.Bounds.Width - 10.0) / 2.0f + 2.0f,
                                15.0f};
      const int variantAngle = mainAngle - variantAngleOffset / 2;
      thumbnailWidget->Variants.push_back(AlbumThumbnailSpriteInfo{
          .ThumbnailSprite = sprite, .Origin = origin, .Angle = variantAngle});
      CornersQuad variantBounds =
          RectF{gridDispPosition.x - sprite.Bounds.Width / 2,
                gridDispPosition.y, sprite.Bounds.Width, sprite.Bounds.Height};
      if (maxBounds.Width == 0 || maxBounds.Height == 0) {
        maxBounds.X = variantBounds.Center().x;
        maxBounds.Y = variantBounds.Center().y;
      }
      variantBounds.Rotate(ScrWorkAngleToRad(variantAngle),
                           gridDispPosition + origin);
      maxBounds = RectF::BoundingBox(variantBounds, maxBounds);
    }
    thumbnailWidget->Enabled = !thumbnailWidget->IsLocked;
    thumbnailWidget->Bounds = maxBounds;
    if (page.size() <= thumbnailEntry.IndexInPage) {
      page.resize(thumbnailEntry.IndexInPage + 1, nullptr);
    }
    page[thumbnailEntry.IndexInPage] = thumbnailWidget;
    MainItems.Add(thumbnailWidget);
    itemCountInPage++;
    index++;
  }
  for (const auto& thum : ThumbnailPages[ActivePage]) {
    if (!thum) continue;
    thum->Show();
    if (!CurrentlyFocusedElement) {
      CurrentlyFocusedElement = thum;
      CurrentlyFocusedElement->HasFocus = true;
    }
  }
  SetThumbnailDirections();
}

void AlbumMenu::UpdateCGViewer(float dt) {
  using namespace Vm::Interface;
  const int activeSurface = CGViewer->ViewBufId[1];
  const int bufId = ScrWork[SW_BG1SURF + activeSurface];
  const auto* background2D = Backgrounds2D[bufId];
  const auto heightRatio = Profile::Game::Get().DesignHeight /
                           background2D->BgSprite.Sheet.DesignHeight;
  if (GetFlag(SF_ALBUMLOAD) && GetFlag(SF_ALBUMLOAD_COMPLETE)) {
    SetFlag(SF_ALBUMLOAD, 0);
    SetFlag(SF_ALBUMLOAD_COMPLETE, 0);

    // Fit to height
    CGViewer->DestRect[1].Height =
        Backgrounds2D[bufId]->BgSprite.ScaledHeight() * heightRatio;
    CGViewer->DestRect[1].Width =
        Backgrounds2D[bufId]->BgSprite.ScaledWidth() * heightRatio;
    CGViewer->DestRect[1].X =
        (Profile::Game::Get().DesignWidth - CGViewer->DestRect[1].Width) / 2;
    CGViewer->DestRect[1].Y =
        (Profile::Game::Get().DesignHeight - CGViewer->DestRect[1].Height) / 2;

    return;
  }
  if (CGViewer->PageSwapAnimation.State == AnimationState::Playing) return;
  if (CGViewer->TransitionDuration.State == AnimationState::Playing) return;

  if (CGViewer->TransitionDuration.IsOut() && AlbumModeChangeAnimation.IsIn()) {
    if (CGViewer->StartHide)
      AlbumModeChangeAnimation.StartOut();
    else
      CGViewer->TransitionDuration.StartIn();
    return;
  }
  if (!GetFlag(SF_ALBUMLOAD) && AlbumModeChangeAnimation.IsOut()) {
    CGViewer = std::nullopt;
    IsFocused = true;
    return;
  }

  if (Vm::Interface::PADinputButtonWentDown & Vm::Interface::PAD1X) {
    CGViewer->EnableGuide = !CGViewer->EnableGuide;
  }
  CGViewer->CGViewerPanZoom(dt);

  if (CGViewer->PageSwapAnimation.IsIn()) {
    CGViewer->DestRect[0] = RectF{};
    CGViewer->PageSwapAnimation.Progress = 0.0f;
  }
  const bool controllerADown = PADinputButtonWentDown & PAD1A;
  const bool mouseWentUp =
      (Vm::Interface::PADinputMouseWentDown & PAD1A) == 0 &&
      (Vm::Interface::PADinputMouseIsDown & PAD1A) == 0 && CGViewer->WasClicked;

  if (controllerADown || (mouseWentUp && CGViewer->ClickHoldTime < 0.1)) {
    const auto& variants = CGViewer->ClickedThumbnail.get().Variants;
    CGViewer->ActiveVariantIndex++;
    if (CGViewer->ActiveVariantIndex < std::ssize(variants)) {
      ScrWork[SW_ALBUM_LOADFILE] =
          Profile::SaveSystem::Get().AlbumData[CGViewer->ActiveThumbnailIndex]
                                              [CGViewer->ActiveVariantIndex][0];
      std::swap(CGViewer->ViewBufId[0], CGViewer->ViewBufId[1]);
      std::swap(CGViewer->DestRect[0], CGViewer->DestRect[1]);
      ScrWork[SW_ALBUM_LOADBUF] = CGViewer->ViewBufId[1] ? 2 : 1;
      SetFlag(SF_ALBUMLOAD, 1);
      SetFlag(SF_ALBUMLOAD_COMPLETE, 0);
      CGViewer->PageSwapAnimation.StartIn();
    } else {
      CGViewer->TransitionDuration.StartOut();
      CGViewer->StartHide = true;
      return;
    }
  } else if (Vm::Interface::PADinputButtonWentDown & Vm::Interface::PAD1B ||
             Vm::Interface::PADinputMouseWentDown & Vm::Interface::PAD1B) {
    CGViewer->TransitionDuration.StartOut();
    CGViewer->StartHide = true;
    return;
  }
  // Click release delay handling
  if ((Vm::Interface::PADinputMouseWentDown & PAD1A) && !CGViewer->WasClicked) {
    CGViewer->WasClicked = true;
  }
  if (Vm::Interface::PADinputMouseIsDown & Vm::Interface::PAD1A) {
    CGViewer->ClickHoldTime += dt;
  }
  if (mouseWentUp) {
    CGViewer->ClickHoldTime = 0.0f;
    CGViewer->WasClicked = false;
  }
}

void AlbumCGViewer::CGViewerPanZoom(float dt) {
  using namespace Vm::Interface;
  const int activeSurface = ViewBufId[1];
  const int bufId = ScrWork[SW_BG1SURF + activeSurface];

  const auto& game = Profile::Game::Get();
  const glm::vec2 screenCenter = {game.DesignWidth / 2.0f,
                                  game.DesignHeight / 2.0f};

  float& x = DestRect[1].X;
  float& y = DestRect[1].Y;
  float& w = DestRect[1].Width;
  float& h = DestRect[1].Height;

  glm::vec2 scaleOrigin = screenCenter;

  const bool touchingLeft = w > game.DesignWidth && x >= 0;
  const bool touchingRight = w > game.DesignWidth && x + w <= game.DesignWidth;
  const bool touchingTop = h > game.DesignHeight && y >= 0;
  const bool touchingBottom =
      h > game.DesignHeight && y + h <= game.DesignHeight;

  const bool scrollUp = Input::MouseWheelDeltaY > 0;
  const bool scrollDown = Input::MouseWheelDeltaY < 0;

  bool zoomingOut = (PADinputButtonIsDown & PADcustom[36]) || scrollUp;
  bool zoomingIn = (PADinputButtonIsDown & PADcustom[37]) || scrollDown;

  if (zoomingOut) {
    if (touchingLeft && touchingTop && touchingRight && touchingBottom)
      scaleOrigin = screenCenter;
    else if (((touchingLeft && touchingTop) || (touchingRight && touchingTop) ||
              (touchingLeft && touchingBottom) ||
              (touchingRight && touchingBottom)))
      scaleOrigin = {x, y};
    if (touchingLeft)
      scaleOrigin = glm::vec2(x, scaleOrigin.y);
    else if (touchingRight)
      scaleOrigin = glm::vec2(x + w, scaleOrigin.y);
    else if (touchingTop)
      scaleOrigin = glm::vec2(scaleOrigin.x, y);
    else if (touchingBottom)
      scaleOrigin = glm::vec2(scaleOrigin.x, y + DestRect[1].Height);
  }

  const bool isWidthSnapped = std::abs(game.DesignWidth - w) < 5;
  const bool waitSnappedWidth =
      isWidthSnapped && (PADinputButtonIsDown & PADcustom[36] ||
                         PADinputButtonIsDown & PADcustom[37]);
  if (waitSnappedWidth) {  // Width match snap delay
    SnapWidthHoldTime += dt;
  } else if (WasZoomHeld) {
    SnapWidthHoldTime = 0.0f;
  }

  const float initScaleFactorOut =
      (scrollUp || w < game.DesignWidth) ? 0.97f : 0.99f;
  const float initScaleFactorIn =
      (scrollDown || w < game.DesignWidth) ? 1.03f : 1.01f;
  float scaleFactor = zoomingIn    ? initScaleFactorIn
                      : zoomingOut ? initScaleFactorOut
                                   : 1.0f;

  if (Input::CurrentPinch.has_value()) {
    scaleFactor = Input::CurrentPinch->CurrentScale;
    scaleOrigin = Input::CurrentPinch->MidPoint;
    zoomingIn = scaleFactor > 1.0f;
    zoomingOut = scaleFactor < 1.0f;
  }
  Input::ClearPinchGesture();

  // Scaling controls
  if (zoomingOut) {  // Zoom out
    if (h > game.DesignHeight &&
        !(WasZoomHeld && waitSnappedWidth && SnapWidthHoldTime < 0.2f)) {
      const float nextHeight = h * scaleFactor;
      const float nextWidth = w * scaleFactor;
      if (nextHeight < game.DesignHeight) {  // Max height
        scaleFactor = game.DesignHeight / h;
      }
      if (w > game.DesignWidth && nextWidth < game.DesignWidth) {
        scaleFactor = game.DesignWidth / w;  // Snap to width
      }
      DestRect[1].Scale({scaleFactor, scaleFactor}, scaleOrigin);
    }
  } else if (zoomingIn) {  // Zoom in
    const float maxScale = 2.0f;
    const float currentScale = w / Backgrounds2D[bufId]->BgSprite.Bounds.Width;
    if (currentScale < maxScale &&
        !(WasZoomHeld && waitSnappedWidth && SnapWidthHoldTime < 0.2f)) {
      float nextScale = currentScale * scaleFactor;
      const float nextWidth = w * scaleFactor;
      if (nextScale > maxScale) {  // Max width scaling
        scaleFactor = maxScale / currentScale;
      }
      if (w < game.DesignWidth && nextWidth > game.DesignWidth) {
        scaleFactor = game.DesignWidth / w;  // Snap to width
      }
      DestRect[1].Scale({scaleFactor, scaleFactor}, scaleOrigin);
    }
  }
  WasZoomHeld = zoomingOut || zoomingIn;

  // Pan controls
  if (PADinputButtonIsDown & PADcustom[0]) y += 30.0f;  // UP
  if (PADinputButtonIsDown & PADcustom[1]) y -= 30.0f;  // DOWN
  if (PADinputButtonIsDown & PADcustom[2]) x += 30.0f;  // LEFT
  if (PADinputButtonIsDown & PADcustom[3]) x -= 30.0f;  // RIGHT

  if (ClickHoldTime > 0.1 &&
      (PADinputMouseIsDown & PAD1A || Input::TouchHeldDown)) {
    const glm::vec2 mouseDelta = Input::CurMousePos - Input::PrevMousePos;
    x += mouseDelta.x;
    y += mouseDelta.y;
    RequestCursor(CursorType::Pointer);
  }

  // --- Clamp or center after zoom and pan ---

  // Horizontal adjustment
  if (w <= game.DesignWidth) {
    // Center if smaller
    x = (game.DesignWidth - w) * 0.5f;
  } else {
    // Clamp if larger
    if (x > 0) x = 0;
    if (x + w < game.DesignWidth) x = game.DesignWidth - w;
  }

  // Vertical adjustment
  if (h <= game.DesignHeight) {
    // Center if smaller
    y = (game.DesignHeight - h) * 0.5f;
  } else {
    // Clamp if larger
    if (y > 0) y = 0;
    if (y + h < game.DesignHeight) y = game.DesignHeight - h;
  }
}

void AlbumMenu::UpdateThumbnail(float dt) {
  using namespace Vm::Interface;
  LibrarySubmenu::Update(dt);
  ThumbnailThumbBlink.Update(dt);
  if (!IsFocused) return;
  const auto updatePages = [this](uint8_t prevPg, uint8_t nextPg) {
    if (prevPg != nextPg) {
      if (CurrentlyFocusedElement) {
        CurrentlyFocusedElement = nullptr;
      }
      const auto& prevPageThumbnails = ThumbnailPages[prevPg];
      for (const auto& thum : prevPageThumbnails) {
        if (!thum) continue;
        thum->Hide();
      }
      AlbumPgChangeAnimation.StartIn();
    }
  };
  const uint8_t prevPg = ActivePage;
  if (AlbumPgChangeAnimation.IsOut()) {
    PrevPage = prevPg;
    if (PADinputButtonWentDown & PADcustom[7] || Input::MouseWheelDeltaY > 0 ||
        Input::TouchFlickRight) {
      ActivePage = (ActivePage == 0)
                       ? static_cast<uint8_t>(ThumbnailPages.size()) - 1
                       : ActivePage - 1;
      updatePages(PrevPage, ActivePage);
    } else if (PADinputButtonWentDown & PADcustom[8] ||
               Input::MouseWheelDeltaY < 0 || Input::TouchFlickLeft) {
      ActivePage = (ActivePage + 1) % ThumbnailPages.size();
      updatePages(PrevPage, ActivePage);
    }
  } else if (AlbumPgChangeAnimation.IsIn()) {
    const auto& curPage = ThumbnailPages[ActivePage];
    for (const auto& thum : curPage) {
      if (!thum) continue;
      thum->Show();
      if (!CurrentlyFocusedElement) {
        CurrentlyFocusedElement = thum;
        CurrentlyFocusedElement->HasFocus = true;
      }
    }
    AlbumPgChangeAnimation.StartOut();
  }
  if (!CurrentlyFocusedElement) {
    auto thumItr = std::find_if(ThumbnailPages[ActivePage].begin(),
                                ThumbnailPages[ActivePage].end(),
                                [](const auto& btn) { return btn; });
    if (thumItr != ThumbnailPages[ActivePage].end()) {
      CurrentlyFocusedElement = *thumItr;
      CurrentlyFocusedElement->HasFocus = true;
    }
  }
}

void AlbumMenu::Update(float dt) {
  MainItems.Tint.a = FadeAnimation.Progress;
  const auto* prevBtn = CurrentlyFocusedElement;
  AlbumPgChangeAnimation.Update(dt);
  AlbumModeChangeAnimation.Update(dt);
  if (!CGViewer) {
    UpdateThumbnail(dt);
    if (CurrentlyFocusedElement != prevBtn) {
      if (State == Shown && IsFocused && prevBtn != nullptr) {
        Audio::PlayInGroup(Audio::ACG_SE, "sysse", 1, false, 0);
      }
      ThumbnailThumbBlink.StartIn();
    }
  } else {
    CGViewer->PageSwapAnimation.Update(dt);
    CGViewer->TransitionDuration.Update(dt);
    UpdateCGViewer(dt);
  }
}

void AlbumMenu::RenderCGViewer() {
  if (!CGViewer) return;
  const glm::vec4 tint(1.0f, 1.0f, 1.0f, CGViewer->TransitionDuration.Progress);
  Renderer->DrawSprite(Sprite{},
                       RectF{0, 0, Profile::Game::Get().DesignWidth,
                             Profile::Game::Get().DesignHeight},
                       tint);
  const int fadingSurface = CGViewer->ViewBufId[0];
  const int activeSurface = CGViewer->ViewBufId[1];
  if (CGViewer->PageSwapAnimation.State == AnimationState::Playing) {
    const float swapTint = CGViewer->PageSwapAnimation.Progress;
    Renderer->DrawSprite(
        Backgrounds2D[ScrWork[SW_BG1SURF + fadingSurface]]->BgSprite,
        CGViewer->DestRect[0], tint * (1 - swapTint));
    Renderer->DrawSprite(
        Backgrounds2D[ScrWork[SW_BG1SURF + activeSurface]]->BgSprite,
        CGViewer->DestRect[1], tint * swapTint);
  } else {
    Renderer->DrawSprite(
        Backgrounds2D[ScrWork[SW_BG1SURF + activeSurface]]->BgSprite,
        CGViewer->DestRect[1], tint);
  }
}

void AlbumMenu::Render() {
  LibrarySubmenu::Render();
  const glm::vec4 pgBtnTint =
      glm::vec4{1.0f, 1.0f, 1.0f, FadeAnimation.Progress};
  const uint8_t dispPrevPg = PrevPage + 1;
  const uint8_t dispActivePg = ActivePage + 1;
  const auto& libraryMenu = Profile::CCLCC::LibraryMenu::Get();
  Renderer->DrawSprite(libraryMenu.AlbumPageNumberSprites[dispActivePg / 10],
                       libraryMenu.AlbumPageNumberPositions[0], pgBtnTint);
  if (dispActivePg != dispPrevPg) {
    const float totalProgress =
        static_cast<int>(AlbumPgChangeAnimation.Direction) +
                static_cast<int>(AnimationDirection::In)
            ? AlbumPgChangeAnimation.Progress / 2.0f
            : (1.0f + (1.0f - AlbumPgChangeAnimation.Progress)) / 2.0f;
    const float alpha = pgBtnTint.a * totalProgress;
    const float prevAlpha = 1.0f - alpha;
    Renderer->DrawSprite(libraryMenu.AlbumPageNumberSprites[dispPrevPg % 10],
                         libraryMenu.AlbumPageNumberPositions[1],
                         pgBtnTint * glm::vec4{1.0f, 1.0f, 1.0f, prevAlpha});
    Renderer->DrawSprite(libraryMenu.AlbumPageNumberSprites[dispActivePg % 10],
                         libraryMenu.AlbumPageNumberPositions[1],
                         pgBtnTint * glm::vec4{1.0f, 1.0f, 1.0f, alpha});

  } else {
    Renderer->DrawSprite(libraryMenu.AlbumPageNumberSprites[dispActivePg % 10],
                         libraryMenu.AlbumPageNumberPositions[1], pgBtnTint);
  }
  Renderer->DrawSprite(libraryMenu.AlbumCameraPageIconSprite,
                       libraryMenu.AlbumCameraPageIconPosition, pgBtnTint);
}
}  // namespace Impacto::UI::CCLCC