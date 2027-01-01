#include "musicmenu.h"

#include "../../profile/ui/extramenus.h"
#include "../../profile/games/mo6tw/musicmenu.h"
#include "../../profile/ui/backlogmenu.h"
#include "../../renderer/renderer.h"
#include "../../mem.h"
#include "../../profile/scriptvars.h"
#include "../../data/savesystem.h"
#include "../../audio/audiochannel.h"
#include "../../audio/audiosystem.h"
#include "../../vm/interface/input.h"

namespace Impacto {
namespace UI {
namespace MO6TW {

using namespace Impacto::Profile::ScriptVars;

using namespace Impacto::UI::Widgets;

using namespace Impacto::Vm::Interface;

void MusicMenu::MusicButtonOnClick(Button* target) {
  if (target->IsLocked) return;

  SwitchToTrack(target->Id);
}

MusicMenu::MusicMenu() {
  FadeAnimation.Direction = AnimationDirection::In;
  FadeAnimation.LoopMode = AnimationLoopMode::Stop;
  const auto& musicMenu = Profile::MO6TW::MusicMenu::Get();
  FadeAnimation.DurationIn = musicMenu.FadeInDuration;
  FadeAnimation.DurationOut = musicMenu.FadeOutDuration;

  MainItems = new Group(this);
  MainItems->WrapFocus = false;
  BackgroundItems = new Group(this);
  BackgroundItems->FocusLock = false;
  Timer = new Group(this);
  Timer->FocusLock = false;

  BackgroundItems->Add(
      new Label(musicMenu.ItemsWindow, musicMenu.ItemsWindowPosition));
  BackgroundItems->Add(
      new Label(musicMenu.PlaybackWindow, musicMenu.PlaybackWindowPosition));
  NullSprite = Sprite();
  NullSprite.Bounds = RectF(0.0f, 0.0f, 0.0f, 0.0f);
  Thumbnail = new Label(NullSprite, musicMenu.ThumbnailPosition);
  BackgroundItems->Add(Thumbnail);
  CurrentlyPlaying =
      new Label(NullSprite, musicMenu.CurrentlyPlayingLabelPosition);
  BackgroundItems->Add(CurrentlyPlaying);
  PlaybackModeLabel = new Label(musicMenu.PlaybackModeLabels[PlaybackMode],
                                musicMenu.PlaybackModeLabelPosition);
  BackgroundItems->Add(PlaybackModeLabel);

  auto onClick = [this](auto* btn) { return MusicButtonOnClick(btn); };

  MainItems->RenderingBounds = musicMenu.ItemsWindowRenderingBounds;
  MainItems->HoverBounds = musicMenu.ItemsWindowRenderingBounds;
  auto pos = musicMenu.MusicListInitialPosition;
  for (int i = 0; i < Profile::MO6TW::MusicMenu::MusicTrackCount; i++) {
    auto button = new Button(i, musicMenu.ItemNames[i], musicMenu.ItemNames[i],
                             Profile::BacklogMenu::Get().EntryHighlight, pos);
    button->HighlightOffset = musicMenu.ItemNameHighlightOffset;
    button->LockedSprite = musicMenu.LockedItem;
    button->OnClickHandler = onClick;
    MainItems->Add(button, FDIR_DOWN);

    pos += musicMenu.MusicListMargin;
  }

  MusicListY = musicMenu.ScrollbarStart;
  float totalHeight = musicMenu.MusicListMargin.y *
                      (Profile::MO6TW::MusicMenu::MusicTrackCount + 1);
  MainItems->Bounds = RectF(musicMenu.MusicListInitialPosition.x,
                            musicMenu.MusicListInitialPosition.y,
                            musicMenu.ItemNames[0].ScaledWidth(), totalHeight);
  auto scrollbar =
      new Scrollbar(0, musicMenu.ScrollbarPosition, musicMenu.ScrollbarStart,
                    musicMenu.ScrollbarStart - totalHeight +
                        musicMenu.ItemsWindowRenderingBounds.Height,
                    &MusicListY, SBDIR_VERTICAL, musicMenu.ScrollbarTrack,
                    musicMenu.ScrollbarThumb);
  scrollbar->SetScrollAreaBounds(MainItems->HoverBounds);
  BackgroundItems->Add(scrollbar);

  pos = musicMenu.TimerInitialPosition;
  for (int i = 0; i < 8; i++) {
    Timer->Add(new Label(NullSprite, pos));
    pos += musicMenu.TimerMargin;
  }
}

void MusicMenu::Show() {
  if (State != Shown) {
    State = Showing;
    UpdateMusicEntries();
    FadeAnimation.StartIn();
    MainItems->Show();
    BackgroundItems->Show();
    if (UI::FocusedMenu != 0) {
      LastFocusedMenu = UI::FocusedMenu;
      LastFocusedMenu->IsFocused = false;
    }
    IsFocused = true;
    UI::FocusedMenu = this;
  }
}
void MusicMenu::Hide() {
  if (State != Hidden) {
    State = Hiding;
    FadeAnimation.StartOut();
    MainItems->Hide();
    BackgroundItems->Hide();
    Timer->Hide();
    if (LastFocusedMenu != 0) {
      UI::FocusedMenu = LastFocusedMenu;
      LastFocusedMenu->IsFocused = true;
    } else {
      UI::FocusedMenu = 0;
    }
    IsFocused = false;
  }
}

void MusicMenu::UpdateInput(float dt) {
  Menu::UpdateInput(dt);
  if (State == Shown) {
    MainItems->UpdateInput(dt);
    BackgroundItems->UpdateInput(dt);
    if ((PADinputButtonWentDown & PAD1DOWN ||
         PADinputButtonWentDown & PAD1UP) &&
        MainItems->HasFocus) {
      auto focusedEl = CurrentlyFocusedElement;
      if (focusedEl->Bounds.Y < MainItems->RenderingBounds.Y) {
        MusicListY += Profile::MO6TW::MusicMenu::Get().MusicListMargin.y;
      } else if (focusedEl->Bounds.Y + focusedEl->Bounds.Height >
                 MainItems->RenderingBounds.Y +
                     MainItems->RenderingBounds.Height) {
        MusicListY -= Profile::MO6TW::MusicMenu::Get().MusicListMargin.y;
      }
    }

    if (PADinputButtonWentDown & PAD1Y) {
      auto mode = (int)PlaybackMode + 1;
      if (mode > 3) mode = 0;
      PlaybackMode = (MusicPlaybackMode)mode;
      if (PlaybackMode == MPM_RepeatOne) {
        Audio::Channels[Audio::AC_BGM0]->SetLooping(true);
      } else {
        Audio::Channels[Audio::AC_BGM0]->SetLooping(false);
      }
      PlaybackModeLabel->SetSprite(
          Profile::MO6TW::MusicMenu::Get().PlaybackModeLabels[PlaybackMode]);
    }

    if (PADinputButtonWentDown & PAD1X) {
      SwitchToTrack(-1);
    }
  }
}

void MusicMenu::Update(float dt) {
  UpdateInput(dt);

  FadeAnimation.Update(dt);
  if (ScrWork[SW_MUSICMODE_ALPHA] < 256 && State == Shown) {
    Hide();
  } else if (ScrWork[SW_MUSICMODE_ALPHA] == 256 && State == Hidden) {
    Show();
  }

  if (ScrWork[SW_MUSICMODE_ALPHA] == 256 && FadeAnimation.IsIn())
    State = Shown;
  else if (FadeAnimation.IsOut()) {
    State = Hidden;
  }

  if (State != Hidden) {
    BackgroundItems->Update(dt);
    MainItems->Update(dt);
    MainItems->MoveTo(glm::vec2(MainItems->Bounds.X, MusicListY));

    UpdateMusicTimer();
    if (CurrentlyPlayingTrackId != -1 &&
        Audio::Channels[Audio::AC_BGM0]->GetState() == Audio::ACS_Stopped) {
      int trackId;
      if (PlaybackMode == MPM_One) {
        trackId = -1;
      } else {
        trackId = GetNextTrackId(CurrentlyPlayingTrackId + 1);
        if (trackId == Profile::MO6TW::MusicMenu::MusicTrackCount) {
          if (PlaybackMode == MPM_RepeatPlaylist) {
            trackId = GetNextTrackId(0);
          } else if (PlaybackMode == MPM_Playlist) {
            trackId = -1;
          }
        }
      }
      SwitchToTrack(trackId);
    }
  }
}

void MusicMenu::Render() {
  if (State == Hidden) return;

  glm::vec4 col(1.0f, 1.0f, 1.0f, FadeAnimation.Progress);
  Renderer->DrawSprite(Profile::MO6TW::MusicMenu::Get().BackgroundSprite,
                       glm::vec2(0.0f, 0.0f), col);
  BackgroundItems->Tint = col;
  BackgroundItems->Render();
  MainItems->Tint = col;
  MainItems->Render();
  Timer->Tint.a *= col.a;
  Timer->Render();
}

void MusicMenu::UpdateMusicEntries() {
  for (auto el : MainItems->Children) {
    auto button = static_cast<Button*>(el);
    button->IsLocked = !SaveSystem::GetBgmFlag(
        Profile::MO6TW::MusicMenu::Get().Playlist[button->Id]);
  }
}

void MusicMenu::UpdateMusicTimer() {
  if (Audio::Channels[Audio::AC_BGM0]->GetState() == Audio::ACS_Stopped) {
    Timer->Hide();
  } else {
    int position = (int)Audio::Channels[Audio::AC_BGM0]->PositionInSeconds();
    auto seconds = position % 3600 % 60;
    auto minutes = position % 3600 / 60;
    auto hours = position / 3600;
    std::string time =
        fmt::format("{:02d}:{:02d}:{:02d}", hours, minutes, seconds);
    for (int i = 0; i < 8; i++) {
      auto label = static_cast<Label*>(Timer->Children.at(i));
      label->SetSprite(
          time[i] == ':'
              ? Profile::MO6TW::MusicMenu::Get()
                    .TimerChars[Profile::MO6TW::MusicMenu::TimerCharCount - 1]
              : Profile::MO6TW::MusicMenu::Get().TimerChars[time[i] - '0']);
    }
  }
}

void MusicMenu::SwitchToTrack(int id) {
  CurrentlyPlayingTrackId = id;
  if (id == -1) {
    Audio::Channels[Audio::AC_BGM0]->Stop(0.5f);
    Thumbnail->SetSprite(NullSprite);
    CurrentlyPlaying->SetSprite(NullSprite);
    Timer->Hide();
    return;
  }

  Audio::Channels[Audio::AC_BGM0]->Play(
      "bgm", Profile::MO6TW::MusicMenu::Get().Playlist[id],
      PlaybackMode == MPM_RepeatOne, 0.5f);
  Thumbnail->SetSprite(Profile::MO6TW::MusicMenu::Get().Thumbnails[id]);
  CurrentlyPlaying->SetSprite(Profile::MO6TW::MusicMenu::Get().ItemNames[id]);
  Timer->Show();
}

inline int MusicMenu::GetNextTrackId(int id) {
  while (
      !SaveSystem::GetBgmFlag(Profile::MO6TW::MusicMenu::Get().Playlist[id])) {
    id += 1;
    if (id == Profile::MO6TW::MusicMenu::MusicTrackCount) {
      if (PlaybackMode == MPM_RepeatPlaylist) {
        id = 0;
      } else if (PlaybackMode == MPM_Playlist) {
        id = -1;
        break;
      }
    }
  }
  return id;
}

}  // namespace MO6TW
}  // namespace UI
}  // namespace Impacto