#include "albummenu.h"

#include "../../profile/ui/extramenus.h"
#include "../../profile/games/mo6tw/albummenu.h"
#include "../../renderer/renderer.h"
#include "../../mem.h"
#include "../../profile/scriptvars.h"
#include "../../data/savesystem.h"
#include "../../vm/interface/input.h"
#include "../../ui/widgets/mo6tw/albumcharacterbutton.h"
#include "../../ui/widgets/mo6tw/albumthumbnailbutton.h"
#include "../../profile/data/savesystem.h"

namespace Impacto {
namespace UI {
namespace MO6TW {

using namespace Impacto::Profile::ScriptVars;

using namespace Impacto::Vm::Interface;

using namespace Impacto::UI::Widgets;

void AlbumMenu::CharacterButtonOnClick(Button* target) {
  if (!(target->Id == Profile::MO6TW::AlbumMenu::Get().YunoButtonIdx &&
        target->IsLocked))
    SwitchToCharacter(target->Id);
}

void AlbumMenu::ArrowUpOnClick(Widgets::Button* target) { MoveImageGrid(); }

void AlbumMenu::ArrowDownOnClick(Widgets::Button* target) { MoveImageGrid(); }

void AlbumMenu::CgOnClick(Widgets::Button* target) {
  ShowCgViewer = true;
  CgViewerWidget->LoadCgSprites((size_t)target->Id, "bg",
                                Profile::SaveSystem::AlbumData[target->Id]);
}

void AlbumMenu::OnCgVariationEnd(Widgets::CgViewer* target) {
  CgViewerGroup->Hide();
  ShowCgViewer = false;
}

AlbumMenu::AlbumMenu() {
  FadeAnimation.Direction = AnimationDirection::In;
  FadeAnimation.LoopMode = AnimationLoopMode::Stop;
  const auto& albumMenu = Profile::MO6TW::AlbumMenu::Get();
  FadeAnimation.DurationIn = albumMenu.FadeInDuration;
  FadeAnimation.DurationOut = albumMenu.FadeOutDuration;

  ArrowsAnimation.Direction = AnimationDirection::In;
  ArrowsAnimation.LoopMode = AnimationLoopMode::ReverseDirection;
  ArrowsAnimation.SetDuration(albumMenu.ArrowsAnimationDuration);
  ArrowsAnimation.StartIn();

  CgViewerWidget = new CgViewer();
  CgViewerWidget->OnVariationEndHandler = [this](auto* btn) {
    return OnCgVariationEnd(btn);
  };
  CgViewerGroup = new Group(this);
  CgViewerGroup->Add(CgViewerWidget, FDIR_DOWN);

  MainItems = new Group(this);
  SecondaryItems = new Group(this);
  SecondaryItems->FocusLock = false;
  ImageGrid = new Group(this);
  ImageGrid->RenderingBounds = albumMenu.ThumbnailGridBounds;
  ImageGrid->HoverBounds = albumMenu.ThumbnailGridBounds;
  ImageGrid->WrapFocus = false;
  auto pos = albumMenu.InitialButtonPosition;
  int idx = 0;

  auto characterOnClick = [this](auto* btn) {
    return CharacterButtonOnClick(btn);
  };

  for (int i = 0; i < Profile::MO6TW::AlbumMenu::CharacterButtonCount; i++) {
    if (idx % 2 == 0)
      pos.x = albumMenu.ButtonEvenX;
    else
      pos.x = albumMenu.ButtonOddX;

    const Sprite *sprite, *lockedSprite, *highlightedSprite,
        *highlightedLockedSprite;
    if (idx == albumMenu.YunoButtonIdx || idx == albumMenu.SuzuButtonIdx) {
      sprite = &albumMenu.CharacterButtonSprites[i + 1];
      lockedSprite = &albumMenu.CharacterButtonSprites[i];
      highlightedSprite = &albumMenu.HighlightedCharacterButtonSprites[i + 1];
      highlightedLockedSprite = &albumMenu.HighlightedCharacterButtonSprites[i];
      i += 1;
    } else {
      sprite = &albumMenu.CharacterButtonSprites[i];
      lockedSprite = sprite;
      highlightedSprite = &albumMenu.HighlightedCharacterButtonSprites[i];
      highlightedLockedSprite = highlightedSprite;
    }
    auto button = new Widgets::MO6TW::AlbumCharacterButton(
        idx, *sprite, *lockedSprite, *highlightedSprite,
        *highlightedLockedSprite, pos, albumMenu.HighlightAnimationDuration);
    button->OnClickHandler = characterOnClick;
    MainItems->Add(button, FDIR_DOWN);
    pos += albumMenu.ButtonMargin;
    idx += 1;
  }

  Arrows = new Group(this);
  Arrows->FocusLock = false;
  Sprite nullSprite = Sprite();
  nullSprite.Bounds = RectF(0.0f, 0.0f, 0.0f, 0.0f);
  ArrowUpButton = new Button(0, albumMenu.ArrowUp, albumMenu.ArrowUp,
                             nullSprite, albumMenu.ArrowUpPosition);
  ArrowUpButton->DisabledSprite = nullSprite;
  ArrowUpButton->OnClickHandler = [this](auto* btn) {
    return ArrowUpOnClick(btn);
  };
  ArrowDownButton = new Button(1, albumMenu.ArrowDown, albumMenu.ArrowDown,
                               nullSprite, albumMenu.ArrowDownPosition);
  ArrowDownButton->DisabledSprite = nullSprite;
  ArrowDownButton->OnClickHandler = [this](auto* btn) {
    return ArrowDownOnClick(btn);
  };
  Arrows->Add(ArrowUpButton);
  Arrows->Add(ArrowDownButton);
}

void AlbumMenu::Show() {
  if (State != Shown) {
    State = Showing;
    FadeAnimation.StartIn();
    MainItems->Show();

    const auto& albumMenu = Profile::MO6TW::AlbumMenu::Get();
    auto suzuButton =
        static_cast<Button*>(MainItems->Children.at(albumMenu.SuzuButtonIdx));
    suzuButton->IsLocked = !GetFlag(830);

    int endIdx = albumMenu.YunoButtonIdx ==
                         Profile::MO6TW::AlbumMenu::CharacterPortraitCount
                     ? Profile::MO6TW::AlbumMenu::EventCgCount
                     : albumMenu.ThumbnailOffsets[albumMenu.YunoButtonIdx + 1];
    int totalEvVariations = 0, viewedEvVariations = 0;
    for (int i = albumMenu.ThumbnailOffsets[albumMenu.YunoButtonIdx];
         i < endIdx; i++) {
      int total, viewed;
      SaveSystem::GetEVStatus(i, &total, &viewed);
      totalEvVariations += total;
      viewedEvVariations += viewed;
    }
    // Not used yet
    (void)totalEvVariations;
    auto yunoButton =
        static_cast<Button*>(MainItems->Children.at(albumMenu.YunoButtonIdx));
    yunoButton->IsLocked = viewedEvVariations == 0;

    if (UI::FocusedMenu != 0) {
      LastFocusedMenu = UI::FocusedMenu;
      LastFocusedMenu->IsFocused = false;
    }
    IsFocused = true;
    UI::FocusedMenu = this;
  }
}
void AlbumMenu::Hide() {
  if (State != Hidden) {
    State = Hiding;
    FadeAnimation.StartOut();
    MainItems->Hide();
    if (LastFocusedMenu != 0) {
      UI::FocusedMenu = LastFocusedMenu;
      LastFocusedMenu->IsFocused = true;
    } else {
      UI::FocusedMenu = 0;
    }
    IsFocused = false;
  }
}

void AlbumMenu::UpdateInput(float dt) {
  if (State == Shown) {
    Menu::UpdateInput(dt);
    MainItems->UpdateInput(dt);
    if (ShowCgViewer) {
      CgViewerGroup->UpdateInput(dt);
    } else {
      ImageGrid->UpdateInput(dt);
    }
    if (SelectedCharacterId != -1 && !ShowCgViewer) {
      if ((PADinputButtonWentDown & PAD1DOWN ||
           PADinputButtonWentDown & PAD1UP) &&
          ImageGrid->HasFocus) {
        MoveImageGrid();
      }
    }
    if (PADinputButtonWentDown & PAD1B || PADinputMouseWentDown & PAD1B) {
      if (CgViewerGroup->VisibilityState != Hidden) {
        CgViewerGroup->Hide();
        ShowCgViewer = false;
      } else if (SelectedCharacterId == -1) {
        SetFlag(SF_ALBUMEND, true);
      } else {
        SwitchToCharacter(-1);
      }
    }
  }
}

void AlbumMenu::Update(float dt) {
  UpdateInput(dt);

  FadeAnimation.Update(dt);
  if (ScrWork[SW_ALBUM_ALPHA] < 256 && State == Shown) {
    Hide();
  } else if (ScrWork[SW_ALBUM_ALPHA] == 256 && State == Hidden) {
    Show();
  }

  if (ScrWork[SW_ALBUM_ALPHA] == 256 && FadeAnimation.IsIn())
    State = Shown;
  else if (FadeAnimation.IsOut()) {
    State = Hidden;
  }

  if (State != Hidden) {
    MainItems->Update(dt);
    if (SelectedCharacterId != -1) {
      if (ShowCgViewer) {
        if (CgViewerGroup->VisibilityState == Hidden) CgViewerGroup->Show();
        CgViewerGroup->Update(dt);
      } else {
        ArrowsAnimation.Update(dt);
        ImageGrid->Update(dt);
        if (ImageGrid->Bounds.Y == MaximumImageGridY) {
          ArrowUpButton->Enabled = false;
        } else if (ImageGrid->Bounds.Y == MinimumImageGridY) {
          ArrowDownButton->Enabled = false;
        } else {
          ArrowUpButton->Enabled = true;
          ArrowDownButton->Enabled = true;
        }
      }
    }
  }
}

void AlbumMenu::Render() {
  if (State == Hidden) return;

  glm::vec4 col(1.0f, 1.0f, 1.0f, FadeAnimation.Progress);
  Renderer->DrawSprite(Profile::MO6TW::AlbumMenu::Get().BackgroundSprite,
                       glm::vec2(0.0f, 0.0f), col);
  MainItems->Tint = col;
  MainItems->Render();
  SecondaryItems->Tint = col;
  SecondaryItems->Render();
  ImageGrid->Tint = col;
  ImageGrid->Render();
  Arrows->Tint =
      glm::vec4(1.0f, 1.0f, 1.0f, glm::step(0.5f, ArrowsAnimation.Progress));
  Arrows->Render();
  CgViewerGroup->Render();
}

void AlbumMenu::SwitchToCharacter(int id) {
  SelectedCharacterId = id;
  if (id == -1) {
    SecondaryItems->Hide();
    ImageGrid->Hide();
    Arrows->Hide();
    MainItems->Show();
  } else {
    LoadCharacter(id);
    MainItems->Hide();
    SecondaryItems->Show();
    Arrows->Show();
    ImageGrid->Show();
    FocusStart[FDIR_DOWN] = ImageGrid;
  }
}

void AlbumMenu::LoadCharacter(int id) {
  ImageGrid->Clear();
  SecondaryItems->Clear();
  const auto& albumMenu = Profile::MO6TW::AlbumMenu::Get();
  ImageGrid->Bounds = albumMenu.ThumbnailGridBounds;
  // Others category portrait is split into two sprites
  if (id < Profile::MO6TW::AlbumMenu::CharacterPortraitCount) {
    SecondaryItems->Add(
        new Label(albumMenu.CharacterPortraits[id],
                  glm::vec2(albumMenu.PortraitPosition.x -
                                albumMenu.CharacterPortraits[id].ScaledWidth(),
                            albumMenu.PortraitPosition.y)));
  } else {
    SecondaryItems->Add(
        new Label(albumMenu.OthersPortraitTopPart,
                  glm::vec2(albumMenu.OthersPortraitPosition.x -
                                albumMenu.OthersPortraitTopPart.ScaledWidth(),
                            albumMenu.OthersPortraitPosition.y)));
    SecondaryItems->Add(new Label(
        albumMenu.OthersPortraitBottomPart,
        glm::vec2(albumMenu.OthersPortraitPosition.x -
                      albumMenu.OthersPortraitBottomPart.ScaledWidth(),
                  albumMenu.OthersPortraitPosition.y +
                      albumMenu.OthersPortraitTopPart.ScaledHeight())));
  }

  auto cgOnClick = [this](auto* btn) { return CgOnClick(btn); };

  int row = 1;
  int endIdx = id == Profile::MO6TW::AlbumMenu::CharacterPortraitCount
                   ? Profile::MO6TW::AlbumMenu::EventCgCount
                   : albumMenu.ThumbnailOffsets[id + 1];
  int idx = 0;
  auto pos = albumMenu.ThumbnailGridFirstPosition;
  for (int i = albumMenu.ThumbnailOffsets[id]; i < endIdx; i++) {
    if (idx && idx % albumMenu.ThumbnailsPerRow == 0) {
      row += 1;
      pos.x = albumMenu.ThumbnailGridFirstPosition.x;
      pos.y += albumMenu.ThumbnailGridMargin.y;
    }
    int totalEvVariations, viewedEvVariations;
    SaveSystem::GetEVStatus(i, &totalEvVariations, &viewedEvVariations);
    auto button = new Widgets::MO6TW::AlbumThumbnailButton(
        i, albumMenu.Thumbnails[i], albumMenu.LockedThumbnail,
        albumMenu.ThumbnailHighlightTopLeft,
        albumMenu.ThumbnailHighlightTopRight,
        albumMenu.ThumbnailHighlightBottomLeft,
        albumMenu.ThumbnailHighlightBottomRight, albumMenu.ThumbnailBorder,
        viewedEvVariations, totalEvVariations, pos);
    pos.x += albumMenu.ThumbnailGridMargin.x;
    button->IsLocked = viewedEvVariations == 0;
    button->OnClickHandler = cgOnClick;
    ImageGrid->Add(button, FDIR_RIGHT);
    if (row != 1) {
      button->SetFocus(ImageGrid->Children.at(idx - albumMenu.ThumbnailsPerRow),
                       FDIR_UP);
    }
    idx += 1;
  }

  int totalRows = row;
  idx = 0;
  row = 1;
  for (const auto& el : ImageGrid->Children) {
    if (row != totalRows) {
      Widget* focusTarget;
      if ((idx + albumMenu.ThumbnailsPerRow) >
          static_cast<int>(ImageGrid->Children.size() - 1))
        focusTarget = ImageGrid->Children.back();
      else
        focusTarget = ImageGrid->Children.at(idx + albumMenu.ThumbnailsPerRow);
      el->SetFocus(focusTarget, FDIR_DOWN);
    }

    idx += 1;
    if (idx % albumMenu.ThumbnailsPerRow == 0) {
      row += 1;
    }
  }

  MaximumImageGridY = ImageGrid->Bounds.Y;
  MinimumImageGridY =
      ImageGrid->Bounds.Y -
      (row - albumMenu.ThumbnailsPerColumn) * albumMenu.ThumbnailGridMargin.y;
}

void AlbumMenu::MoveImageGrid() {
  auto focusedEl = CurrentlyFocusedElement;
  if (focusedEl) {
    if (focusedEl->Bounds.Y < ImageGrid->RenderingBounds.Y) {
      ImageGrid->Move(glm::vec2(
          0.0f, Profile::MO6TW::AlbumMenu::Get().ThumbnailGridMargin.y));
    } else if (focusedEl->Bounds.Y + focusedEl->Bounds.Height >
               ImageGrid->RenderingBounds.Y +
                   ImageGrid->RenderingBounds.Height) {
      ImageGrid->Move(glm::vec2(
          0.0f, -Profile::MO6TW::AlbumMenu::Get().ThumbnailGridMargin.y));
    }
  }
}

}  // namespace MO6TW
}  // namespace UI
}  // namespace Impacto