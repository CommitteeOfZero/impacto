#include "moviemenu.h"

#include "../../profile/games/chlcc/moviemenu.h"
#include "../../profile/scriptvars.h"
#include "../../profile/profile_internal.h"
#include "../../renderer/renderer.h"
#include "../../ui/ui.h"
#include "../../vm/interface/input.h"
#include "../../audio/audiosystem.h"
#include "../../profile/games/chlcc/commonmenu.h"
#include "../../ui/widgets/chlcc/moviemenuentrybutton.h"

namespace Impacto {
namespace UI {
namespace CHLCC {
using namespace Impacto::Profile::CHLCC::CommonMenu;
using namespace Impacto::Profile::ScriptVars;

using namespace Impacto::Vm::Interface;

using namespace Impacto::UI::Widgets::CHLCC;

constexpr std::array<MovieButtonEntry, 10> MovieButtonMap{{
    {10, 18},  // 0: PS3 OP / PSP OP
    {0, 19},   // 1: X360 OP / Switch OP
    {1, 11},   // 2: Rimi ED
    {2, 12},   // 3: Nanami ED
    {4, 14},   // 4: Yua ED
    {5, 15},   // 5: Mia ED
    {6, 16},   // 6: Ayase ED
    {3, 13},   // 7: Sena ED
    {7, 17},   // 8: Kozue ED
    {8, 8}     // 9: Seira ED
}};

static bool IsExtraMoviesPresent() {
  static bool isPresent = [] {
    if (!Profile::CHLCC::MovieMenu::Get().MovieExtraVideosEnabled) return false;
    std::map<uint32_t, std::string> listing;
    Io::VfsListFiles("movie", listing);
    // There are 11 videos in the base game: the 10 ones in this menu + the
    // smoke one. If there's more than that, it means the PSP videos are in.
    return listing.size() > Profile::CHLCC::MovieMenu::Movies + 1;
  }();
  return isPresent;
}

void MovieMenu::MovieButtonOnClick(Widgets::Button* target) {
  auto movieButton = static_cast<MovieMenuEntryButton*>(target);
  if (!movieButton->IsLocked) {
    ChoiceMade = true;
    IsChoiceMadeOnce = true;
    ScrWork[SW_MOVIEMODE_CUR] =
        IsExtraMovieModeOn ? MovieButtonMap.at(movieButton->Id).ExtraId
                           : MovieButtonMap.at(movieButton->Id).PhysicalId;
    Audio::Channels[Audio::AC_BGM0]->Stop(0.0f);
  }
}

MovieMenu::MovieMenu() : CommonMenu(false) {
  // Check once in constructor that the ExtraMovieMode is usable, i.e: read VFS
  // once.
  IsExtraMoviesPresent();

  auto onClick = [this](auto* btn) { return MovieButtonOnClick(btn); };

  // Movie Buttons initialization
  MovieItems = new Widgets::Group(this);

  for (int i = 0; i < 10; i++) {
    const auto& movieMenu = Profile::CHLCC::MovieMenu::Get();
    glm::vec2 thumbnailPosition(movieMenu.ThumbnailPositions[i].x,
                                movieMenu.ThumbnailPositions[i].y);
    glm::vec2 boxPosition(movieMenu.BoxPositions[i].x,
                          movieMenu.BoxPositions[i].y);
    MovieMenuEntryButton* movieMenuEntryButton = new MovieMenuEntryButton(
        i, movieMenu.MoviesThumbnails[i], movieMenu.LockedThumbnail,
        thumbnailPosition, boxPosition, IsExtraMovieModeOn);
    movieMenuEntryButton->OnClickHandler = onClick;
    MovieItems->Add(movieMenuEntryButton, FDIR_DOWN);
  }

  auto setFocus = [](Widget* btn, Widget* btn2, FocusDirection dir) {
    FocusDirection oppositeDir = [dir] {
      switch (dir) {
        case FDIR_LEFT:
          return FDIR_RIGHT;
        case FDIR_RIGHT:
          return FDIR_LEFT;
        case FDIR_UP:
          return FDIR_DOWN;
        case FDIR_DOWN:
          return FDIR_UP;
      }
      return FDIR_LEFT;  // unreachable
    }();
    btn->SetFocus(btn2, dir);
    btn2->SetFocus(btn, oppositeDir);
  };
  // Vertical
  setFocus(MovieItems->Children[3], MovieItems->Children[0], FDIR_DOWN);
  setFocus(MovieItems->Children[6], MovieItems->Children[4], FDIR_DOWN);
  setFocus(MovieItems->Children[9], MovieItems->Children[7], FDIR_DOWN);
  // Horizontal
  setFocus(MovieItems->Children[0], MovieItems->Children[4], FDIR_RIGHT);
  setFocus(MovieItems->Children[4], MovieItems->Children[7], FDIR_RIGHT);
  setFocus(MovieItems->Children[7], MovieItems->Children[0], FDIR_RIGHT);

  setFocus(MovieItems->Children[1], MovieItems->Children[5], FDIR_RIGHT);
  setFocus(MovieItems->Children[5], MovieItems->Children[8], FDIR_RIGHT);
  setFocus(MovieItems->Children[8], MovieItems->Children[1], FDIR_RIGHT);

  setFocus(MovieItems->Children[3], MovieItems->Children[6], FDIR_RIGHT);
  setFocus(MovieItems->Children[2], MovieItems->Children[6], FDIR_RIGHT);
  setFocus(MovieItems->Children[6], MovieItems->Children[9], FDIR_RIGHT);
  setFocus(MovieItems->Children[9], MovieItems->Children[2], FDIR_RIGHT);
}

void MovieMenu::Show() {
  if (State != Shown) {
    if (State != Showing) {
      if (ChoiceMade) {
        MenuTransition.Progress = 1.0f;
      }
      MenuTransition.StartIn();
      SelectAnimation.StartIn();
    }
    MovieItems->Show();
    MovieItems->HasFocus = false;
    State = Showing;
    ChoiceMade = false;
    UpdateMovieEntries();
    ScrWork[SW_MOVIEMODE_CUR] = 255;
    if (UI::FocusedMenu != 0) {
      LastFocusedMenu = UI::FocusedMenu;
      LastFocusedMenu->IsFocused = false;
    }
    IsFocused = true;
    UI::FocusedMenu = this;
    MovieItems->Children.front()->HasFocus = true;
    CurrentlyFocusedElement = MovieItems->Children.front();
  }
}

void MovieMenu::Hide() {
  if (State != Hidden) {
    if (State != Hiding) {
      if (ChoiceMade) {
        MenuTransition.Progress = 0.0f;
      }
      MenuTransition.StartOut();
    }
    MovieItems->HasFocus = false;
    State = Hiding;
    if (LastFocusedMenu != 0) {
      UI::FocusedMenu = LastFocusedMenu;
      LastFocusedMenu->IsFocused = true;
    } else {
      UI::FocusedMenu = 0;
    }
    IsFocused = false;
  }
}

void MovieMenu::Render() {
  if (State == Hidden) return;
  const auto& movieMenu = Profile::CHLCC::MovieMenu::Get();
  CommonMenu::DrawSubmenu(movieMenu.BackgroundColor, movieMenu.CircleSprite,
                          movieMenu.MenuTitleText, movieMenu.MenuTitleTextAngle,
                          true);

  if (MenuTransition.Progress <= 0.22f) return;

  glm::vec2 pageOffset = MenuTransition.GetPageOffset();

  MovieItems->MoveTo(pageOffset);
  MovieItems->Render();
  glm::vec2 listPosition = movieMenu.ListPosition + pageOffset;
  Renderer->DrawSprite(movieMenu.MovieList, listPosition);
  DrawButtonPrompt();
  SelectAnimation.Draw(movieMenu.SelectMovie, movieMenu.SelectMoviePos,
                       pageOffset);
}

void MovieMenu::UpdateInput(float dt) {
  Menu::UpdateInput(dt);
  if (State == Shown) {
    MovieItems->UpdateInput(dt);
    if (PADinputButtonWentDown & PAD1B || PADinputMouseWentDown & PAD1B) {
      IsChoiceMadeOnce = false;
    }
    if (IsExtraMoviesPresent() && (PADinputButtonWentDown & PAD1Y)) {
      IsExtraMovieModeOn = !IsExtraMovieModeOn;
    }
  }
}

void MovieMenu::Update(float dt) {
  const int sysMenuCt = ScrWork[SW_SYSMENUCT];

  if (ShouldHide(SF_MOVIEMENU, State)) {
    Hide();
  } else if (ShouldShow(SF_MOVIEMENU, State)) {
    Show();
  }

  if (MenuTransition.IsOut() && (sysMenuCt == 0 || GetFlag(SF_SYSTEMMENU)) &&
      State == Hiding) {
    State = Hidden;
    MovieItems->Hide();
  } else if (MenuTransition.IsIn() && sysMenuCt == 10000 && State == Showing) {
    State = Shown;
    MovieItems->HasFocus = true;
  }

  if (State != Hidden) {
    MenuTransition.Update(dt);
    SelectAnimation.Update(dt);
    if (MenuTransition.Direction == AnimationDirection::Out &&
        MenuTransition.Progress <= 0.72f) {
      if (IsChoiceMadeOnce) {
        TitleFade.Progress = 0.0f;
      }
      TitleFade.StartOut();
    } else if (MenuTransition.IsIn() &&
               (TitleFade.Direction == AnimationDirection::In ||
                TitleFade.IsOut())) {
      if (IsChoiceMadeOnce) {
        TitleFade.Progress = 1.0f;
      }
      TitleFade.StartIn();
    }
    if (State == Shown) {
      UpdateInput(dt);
    }
    MovieItems->Update(dt);
    TitleFade.Update(dt);
    UpdateTitles(Profile::CHLCC::MovieMenu::Get().MenuTitleTextRightPosition,
                 Profile::CHLCC::MovieMenu::Get().MenuTitleTextLeftPosition);
  }
}

void MovieMenu::DrawButtonPrompt() {
  // If ExtraMovieMode is usable, change the button prompt to indicate the
  // PAD1Y action is available.
  const auto& movieMenu = Profile::CHLCC::MovieMenu::Get();
  const ButtonPrompt& finalButtonPromptSprite =
      IsExtraMoviesPresent() ? movieMenu.MovieButtonExtraPrompt
                             : movieMenu.ButtonPromptSprite;
  const glm::vec2 finalButtonPromptPosition =
      IsExtraMoviesPresent() ? movieMenu.MovieButtonExtraPromptPosition
                             : movieMenu.ButtonPromptPosition;

  CommonMenu::DrawButtonPrompt(finalButtonPromptSprite,
                               finalButtonPromptPosition);
}

void MovieMenu::UpdateMovieEntries() {
  for (auto el : MovieItems->Children) {
    auto movieButton = dynamic_cast<MovieMenuEntryButton*>(el);
    if (movieButton->Id == 0 || movieButton->Id == 1) {
      movieButton->IsLocked = false;
    } else {
      movieButton->IsLocked = !(GetFlag(SF_MOVIE_UNLOCK1) ||
                                GetFlag(SF_CLR_END1 + movieButton->Id - 2));
    }
  }
}

}  // namespace CHLCC
}  // namespace UI
}  // namespace Impacto