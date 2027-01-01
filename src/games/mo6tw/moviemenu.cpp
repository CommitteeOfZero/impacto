#include "moviemenu.h"

#include "../../profile/ui/extramenus.h"
#include "../../profile/games/mo6tw/moviemenu.h"
#include "../../renderer/renderer.h"
#include "../../mem.h"
#include "../../profile/scriptvars.h"

namespace Impacto {
namespace UI {
namespace MO6TW {

using namespace Impacto::Profile::ScriptVars;

using namespace Impacto::UI::Widgets;

void MovieMenu::MovieButtonOnClick(Button* target) {
  auto movieButton = static_cast<Widgets::MO6TW::ImageThumbnailButton*>(target);
  if (!movieButton->IsLocked) {
    ScrWork[SW_MOVIEMODE_CUR] = movieButton->Id;
  }
}

MovieMenu::MovieMenu() {
  FadeAnimation.Direction = AnimationDirection::In;
  FadeAnimation.LoopMode = AnimationLoopMode::Stop;
  const auto& movieMenu = Profile::MO6TW::MovieMenu::Get();
  FadeAnimation.DurationIn = movieMenu.FadeInDuration;
  FadeAnimation.DurationOut = movieMenu.FadeOutDuration;

  MainItems = new Group(this);
  MainItems->WrapFocus = false;

  auto onClick = [this](auto* btn) { return MovieButtonOnClick(btn); };

  auto pos = movieMenu.InitialItemPosition;

  Sprite nullSprite = Sprite();
  nullSprite.Bounds = RectF(0.0f, 0.0f, 0.0f, 0.0f);
  auto firstOp = new Widgets::MO6TW::ImageThumbnailButton(
      0, movieMenu.FirstOPTopPartSprite, movieMenu.FirstOPBottomPartSprite,
      nullSprite, movieMenu.SelectionHighlightTopLeft,
      movieMenu.SelectionHighlightTopRight,
      movieMenu.SelectionHighlightBottomLeft,
      movieMenu.SelectionHighlightBottomRight, pos);
  firstOp->OnClickHandler = onClick;
  MainItems->Add(firstOp, FDIR_RIGHT);

  pos.x += movieMenu.ItemOffset.x;

  auto secondOp = new Widgets::MO6TW::ImageThumbnailButton(
      1, movieMenu.SecondOPTopPartSprite, movieMenu.SecondOPBottomPartSprite,
      nullSprite, movieMenu.SelectionHighlightTopLeft,
      movieMenu.SelectionHighlightTopRight,
      movieMenu.SelectionHighlightBottomLeft,
      movieMenu.SelectionHighlightBottomRight, pos);
  secondOp->OnClickHandler = onClick;
  MainItems->Add(secondOp, FDIR_RIGHT);

  pos.x += movieMenu.ItemOffset.x;

  int row = 1;
  int totalRows = movieMenu.ItemCount / movieMenu.ItemsPerRow +
                  (movieMenu.ItemCount % movieMenu.ItemsPerRow != 0);
  for (int i = 2; i < movieMenu.ItemCount; i++) {
    auto item = new Widgets::MO6TW::ImageThumbnailButton(
        i, movieMenu.UnlockedMovieThumbnailSprites[i - 2],
        movieMenu.LockedMovieThumbnailSprites[i - 2],
        movieMenu.SelectionHighlightTopLeft,
        movieMenu.SelectionHighlightTopRight,
        movieMenu.SelectionHighlightBottomLeft,
        movieMenu.SelectionHighlightBottomRight, pos);
    item->OnClickHandler = onClick;
    MainItems->Add(item, FDIR_RIGHT);
    if (row != 1) {
      item->SetFocus(MainItems->Children.at(i - movieMenu.ItemsPerRow),
                     FDIR_UP);
    }

    if ((i + 1) % movieMenu.ItemsPerRow == 0) {
      row += 1;
      pos.x = movieMenu.InitialItemPosition.x;
      pos.y += movieMenu.ItemOffset.y;
    } else {
      pos.x += movieMenu.ItemOffset.x;
    }
  }

  row = 1;
  size_t idx = 0;
  for (const auto& el : MainItems->Children) {
    if (row != totalRows) {
      Widget* focusTarget;
      if ((idx + movieMenu.ItemsPerRow) > MainItems->Children.size() - 1)
        focusTarget = MainItems->Children.back();
      else
        focusTarget = MainItems->Children.at(idx + movieMenu.ItemsPerRow);
      el->SetFocus(focusTarget, FDIR_DOWN);
    }

    idx += 1;
    if (idx % movieMenu.ItemsPerRow == 0) {
      row += 1;
    }
  }
}

void MovieMenu::Show() {
  if (State != Shown) {
    State = Showing;
    FadeAnimation.StartIn();
    MainItems->Show();
    UpdateMovieEntries();
    ScrWork[SW_MOVIEMODE_CUR] = 255;
    if (UI::FocusedMenu != 0) {
      LastFocusedMenu = UI::FocusedMenu;
      LastFocusedMenu->IsFocused = false;
    }
    IsFocused = true;
    UI::FocusedMenu = this;
  }
}
void MovieMenu::Hide() {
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

void MovieMenu::UpdateInput(float dt) {
  Menu::UpdateInput(dt);
  if (State == Shown) {
    MainItems->UpdateInput(dt);
  }
}

void MovieMenu::Update(float dt) {
  UpdateInput(dt);

  FadeAnimation.Update(dt);
  if (ScrWork[SW_MOVIEMODE_ALPHA] < 256 && State == Shown) {
    Hide();
  } else if (ScrWork[SW_MOVIEMODE_ALPHA] == 256 && State == Hidden) {
    Show();
  }

  if (ScrWork[SW_MOVIEMODE_ALPHA] == 256 && FadeAnimation.IsIn())
    State = Shown;
  else if (FadeAnimation.IsOut()) {
    State = Hidden;
  }

  if (State != Hidden) {
    MainItems->Update(dt);
  }
}

void MovieMenu::Render() {
  if (State == Hidden) return;

  glm::vec4 col(1.0f, 1.0f, 1.0f, FadeAnimation.Progress);
  Renderer->DrawSprite(Profile::MO6TW::MovieMenu::Get().BackgroundSprite,
                       glm::vec2(0.0f, 0.0f), col);
  MainItems->Tint = col;
  MainItems->Render();
}

void MovieMenu::UpdateMovieEntries() {
  for (auto el : MainItems->Children) {
    auto movieButton = static_cast<Widgets::MO6TW::ImageThumbnailButton*>(el);
    if (movieButton->Id == 0 || movieButton->Id == 1)
      movieButton->IsLocked = false;
    else
      movieButton->IsLocked = !GetFlag(SF_MOVIE_UNLOCK1 + movieButton->Id);
  }
}

}  // namespace MO6TW
}  // namespace UI
}  // namespace Impacto