#include "musicmenu.h"

#include <numeric>
#include "../../ui/ui.h"
#include "../../profile/games/cclcc/librarymenu.h"
#include "../../video/videosystem.h"
#include "../../vm/interface/input.h"
#include "../../inputsystem.h"
#include "../../text/text.h"
#include "../../profile/dialogue.h"
#include "../../profile/vm.h"
#include "../../data/savesystem.h"
#include "../../audio/audiosystem.h"

namespace Impacto {
namespace UI {
namespace CCLCC {

using namespace Impacto::Profile::ScriptVars;

MusicTrackButton::MusicTrackButton(int id, int position, glm::vec2 pos)
    : Button() {
  Id = id;
  const auto& libraryMenu = Profile::CCLCC::LibraryMenu::Get();
  Bounds = RectF(pos.x, pos.y + libraryMenu.MusicButtonTextYOffset,
                 libraryMenu.MusicButtonBounds.Width,
                 libraryMenu.MusicButtonBounds.Height);
  IsLocked = !SaveSystem::GetBgmFlag(libraryMenu.MusicBGMFlagIds[Id]);
  uint32_t trackTextIndex = 2 * Id;
  auto const trackText = Vm::ScriptGetTextTableStrAddress(
      libraryMenu.MusicStringTableId, trackTextIndex + 6);
  SetText(trackText, libraryMenu.MusicTrackNameSize, RendererOutlineMode::None,
          {libraryMenu.MusicButtonTextColor,
           libraryMenu.MusicButtonTextOutlineColor});
  Bounds = RectF(pos.x, pos.y, libraryMenu.MusicButtonBounds.Width,
                 libraryMenu.MusicButtonBounds.Height);
  HighlightSprite = libraryMenu.MusicButtonHoverSprite;
  FocusedSprite = libraryMenu.MusicButtonSelectSprite;
  HoverBounds = Bounds;
  for (size_t i = 0; i < Text.size(); i++) {
    Text[i].DestRect.X += libraryMenu.MusicTrackNameOffsetX;
  }
  auto const lockedSc3Text = Vm::ScriptGetTextTableStrAddress(
      libraryMenu.MusicStringTableId, libraryMenu.MusicStringLockedIndex);
  Vm::Sc3VmThread dummy;
  dummy.UseMSBBuffers = Profile::Vm::Get().UseMsbStrings;
  dummy.IpOffset = lockedSc3Text.IpOffset;
  dummy.ScriptBufferId = lockedSc3Text.BufferId;
  TextLayoutPlainLine(&dummy, LockedText,
                      *Profile::Dialogue::Get().DialogueFont,
                      libraryMenu.MusicTrackNameSize,
                      {libraryMenu.MusicButtonTextColor,
                       libraryMenu.MusicButtonTextOutlineColor},
                      1.0f,
                      glm::vec2(Bounds.X + libraryMenu.MusicTrackNameOffsetX,
                                Bounds.Y + libraryMenu.MusicButtonTextYOffset),
                      TextAlignment::Left);
  ArtistName = Widgets::Label(
      Vm::ScriptGetTextTableStrAddress(libraryMenu.MusicStringTableId,
                                       trackTextIndex + 7),
      glm::vec2(Bounds.X + libraryMenu.MusicTrackArtistOffsetX,
                Bounds.Y + libraryMenu.MusicButtonTextYOffset),
      (float)libraryMenu.MusicTrackArtistSize, RendererOutlineMode::None,
      {libraryMenu.MusicButtonTextColor,
       libraryMenu.MusicButtonTextOutlineColor});
  assert(0 <= position && position <= 99);
  TextLayoutPlainString(
      fmt::format("{:02}", position), NumberText,
      *Profile::Dialogue::Get().DialogueFont, libraryMenu.MusicTrackNameSize,
      {0xfffffff, 0}, 1.0f,
      glm::vec2(Bounds.X + libraryMenu.MusicTrackNumberOffsetX,
                Bounds.Y + libraryMenu.MusicButtonTextYOffset),
      TextAlignment::Center);
}

void MusicTrackButton::Show() {
  Button::Show();
  ArtistName.Show();
  // todo check locked from bgm flags
}

void MusicTrackButton::Move(glm::vec2 relativePos) {
  const auto& libraryMenu = Profile::CCLCC::LibraryMenu::Get();
  const auto maxY =
      libraryMenu.MusicButtonBounds.Height * libraryMenu.MusicPlayIds.size();
  const float sum = Bounds.Y + relativePos.y;
  float newY = sum;
  if (relativePos.y > 0 && newY > maxY - libraryMenu.MusicButtonBounds.Height) {
    newY -= maxY;
  } else if (relativePos.y < 0 &&
             newY < -libraryMenu.MusicButtonBounds.Height) {
    newY += maxY;
  }

  const float yDiff = (newY - Bounds.Y);

  const auto moveGlyphs = [&](std::span<ProcessedTextGlyph> glyphs,
                              glm::vec2 offset) {
    for (auto& glyph : glyphs) {
      glyph.Move(offset);
    }
  };
  const auto move = [&](glm::vec2 offset) {
    Button::Move(offset);
    ArtistName.Move(offset);
    HoverBounds = Bounds;

    moveGlyphs(NumberText, offset);
    moveGlyphs(LockedText, offset);
  };
  move({relativePos.x, yDiff});
}

void MusicTrackButton::Update(float dt) {
  const int alpha = ((ScrWork[SW_SYSSUBMENUCT] * 32 - 768) * 224) >> 8;
  Tint = glm::vec4(1.0f, 1.0f, 1.0f, alpha / 255.0f);
  Button::Update(dt);
  if (HasFocus && !PrevFocusState) {
    if (Input::CurrentInputDevice != Input::Device::Mouse) {
      Audio::PlayInGroup(Audio::ACG_SE, "sysse", 1, false, 0);
    }
  }
  if (PrevFocusState != HasFocus) {
    PrevFocusState = HasFocus;
  }
}

void MusicTrackButton::Render() {
  if (Enabled) {
    ArtistName.Tint = Tint;
    if (Selected) {
      Renderer->DrawSprite(
          Profile::CCLCC::LibraryMenu::Get().MusicButtonPlayingSprite,
          Profile::CCLCC::LibraryMenu::Get().MusicButtonPlayingDispOffset +
              glm::vec2(Bounds.X, Bounds.Y),
          Tint);
      Renderer->DrawSprite(FocusedSprite, glm::vec2(Bounds.X + 113, Bounds.Y),
                           Tint);
    } else {
      Profile::Dialogue::Get().DialogueFont->DrawProcessedText(NumberText,
                                                               Tint.a);
    }
    if (HasFocus) {
      Renderer->DrawSprite(HighlightSprite, glm::vec2(Bounds.X + 113, Bounds.Y),
                           Tint);
    }
    if (IsLocked) {
      Profile::Dialogue::Get().DialogueFont->DrawProcessedText(LockedText,
                                                               Tint.a);
    } else {
      Profile::Dialogue::Get().DialogueFont->DrawProcessedText(Text, Tint.a);
      ArtistName.Render();
    }
  }
}

MusicModeButton::MusicModeButton(
    Profile::CCLCC::LibraryMenu::MusicMenuPlayingMode& mode)
    : Widgets::Button(), PlayMode(mode) {
  OnClickHandler = [](Widgets::Button* btn) {
    auto* modeBtn = static_cast<MusicModeButton*>(btn);
    ++modeBtn->PlayMode;
    Audio::PlayInGroup(Audio::ACG_SE, "sysse", 1, false, 0);
  };
}

void MusicModeButton::Update(float dt) {
  Widgets::Button::Update(dt);
  NormalSprite =
      Profile::CCLCC::LibraryMenu::Get().MusicPlayingModeSprites[PlayMode];
  FocusedSprite = NormalSprite;
  Bounds = Profile::CCLCC::LibraryMenu::Get()
               .MusicPlayingModeDisplayBounds[PlayMode];
}

MusicMenu::MusicMenu() : LibrarySubmenu(), ModeButton(PlayMode) {
  const auto& libraryMenu = Profile::CCLCC::LibraryMenu::Get();
  MainItems.RenderingBounds = libraryMenu.MusicRenderingBounds;
  MainItems.HoverBounds = libraryMenu.MusicHoverBounds;
  NowPlayingFadeAnimation.DurationIn =
      libraryMenu.MusicNowPlayingNotificationFadeIn;
  NowPlayingFadeAnimation.DurationOut =
      libraryMenu.MusicNowPlayingNotificationFadeOut;
}

void MusicMenu::Show() {
  Audio::Channels[Audio::AC_BGM0]->Stop(0.0f);
  LibrarySubmenu::Show();
}

void MusicMenu::Init() {
  switch (Profile::Vm::Get().GameInstructionSet) {
    case Vm::InstructionSet::LCCSwitch: {
      ScrWork[SW_SYSSUBMENUCTMAX] = 32;
    } break;
    default: {
    }
  }

  const auto musicOnclick = [this](Widgets::Button* target) {
    auto* musicBtn = static_cast<MusicTrackButton*>(target);
    if (musicBtn->IsLocked) {
      Audio::PlayInGroup(Audio::ACG_SE, "sysse", 4, false, 0);
      return;
    }
    if (ModeButton.Hovered) return;
    if (CurrentlyPlayingBtn) CurrentlyPlayingBtn->Selected = false;
    PlayTrack(musicBtn->Id);
    if (PlayMode ==
        Profile::CCLCC::LibraryMenu::MusicMenuPlayingMode::Shuffle) {
      ResetShuffle();
    }
    musicBtn->Selected = true;
    Audio::PlayInGroup(Audio::ACG_SE, "sysse", 2, false, 0);
  };
  const auto& libraryMenu = Profile::CCLCC::LibraryMenu::Get();
  const float maxY =
      libraryMenu.MusicPlayIds.size() * libraryMenu.MusicButtonBounds.Height;

  // Small indie company please understand
  SaveSystem::SetBgmFlag(101, true);
  SaveSystem::SetBgmFlag(131, true);
  CurrentlyFocusedElement = nullptr;
  MainItems.Clear();
  for (size_t pos = 1; pos <= libraryMenu.MusicPlayIds.size(); ++pos) {
    const size_t i = (pos + libraryMenu.MusicPlayIds.size() - 1) %
                     libraryMenu.MusicPlayIds.size();
    const float btnY = fmod(libraryMenu.MusicButtonBounds.Y +
                                libraryMenu.MusicButtonBounds.Height * pos +
                                libraryMenu.MusicButtonBounds.Height * 8,
                            maxY);
    const glm::vec2 btnPos = {libraryMenu.MusicButtonBounds.X, btnY};
    const auto musicItem = new MusicTrackButton((int)i, (int)pos, btnPos);

    musicItem->OnClickHandler = musicOnclick;
    MainItems.Add(musicItem, FDIR_DOWN);
  }
  ResetShuffle();
}

void MusicMenu::StopMusic() {
  if (CurrentlyPlayingBtn) {
    Audio::Channels[Audio::AC_BGM0]->Stop(0.0f);
    CurrentlyPlayingBtn->Selected = false;
    CurrentlyPlayingBtn = nullptr;
    NowPlayingFadeAnimation.StartOut();
    NowPlayingTrackName.ClearText();
  }
}

void MusicMenu::Update(float dt) {
  const auto getNextUnlockedTrack =
      [](size_t current) -> std::optional<size_t> {
    size_t next =
        (current + 1) % Profile::CCLCC::LibraryMenu::Get().MusicPlayIds.size();
    while (!SaveSystem::GetBgmFlag(
               Profile::CCLCC::LibraryMenu::Get().MusicBGMFlagIds[next]) &&
           next != current) {
      next =
          (next + 1) % Profile::CCLCC::LibraryMenu::Get().MusicPlayIds.size();
    }
    return next == current ? std::nullopt : std::make_optional(next);
  };
  if (IsFocused && CurrentlyPlayingBtn &&
      Audio::Channels[Audio::AC_BGM0]->GetState() ==
          Audio::AudioChannelState::ACS_Stopped) {
    switch (PlayMode) {
      case Profile::CCLCC::LibraryMenu::MusicMenuPlayingMode::RepeatOne:
        PlayTrack(CurrentlyPlayingBtn->Id);
        break;
      case Profile::CCLCC::LibraryMenu::MusicMenuPlayingMode::PlayAll: {
        if (CurrentlyPlayingBtn->Id !=
            std::ssize(Profile::CCLCC::LibraryMenu::Get().MusicPlayIds) - 1) {
          auto nextTrack = getNextUnlockedTrack(CurrentlyPlayingBtn->Id);
          if (nextTrack) {
            PlayTrack(*nextTrack);
            break;
          }
        }
        StopMusic();
      } break;
      case Profile::CCLCC::LibraryMenu::MusicMenuPlayingMode::RepeatAll: {
        auto nextTrack = getNextUnlockedTrack(CurrentlyPlayingBtn->Id);
        PlayTrack(nextTrack.value_or(CurrentlyPlayingBtn->Id));
      } break;
      case Profile::CCLCC::LibraryMenu::MusicMenuPlayingMode::Shuffle: {
        if (ShuffleTrackIndices.empty()) {
          ResetShuffle();
        }
        PlayTrack(ShuffleTrackIndices.back());
        ShuffleTrackIndices.pop_back();
      } break;
    }
  }
  LibrarySubmenu::Update(dt);
  ModeButton.HasFocus = ModeButton.Hovered;
  BGWidget.Update(dt);
  NowPlayingFadeAnimation.Update(dt);
  NowPlayingTrackName.Update(dt);
  ModeButton.Update(dt);
  const int alpha = ((ScrWork[SW_SYSSUBMENUCT] * 32 - 768) * 224) >> 8;
  const auto tint =
      glm::vec4(1.0f, 1.0f, 1.0f, alpha / 255.0f * FadeAnimation.Progress);
  MainItems.Tint = tint;
  BGWidget.Tint = tint;
  NowPlayingTrackName.Tint = tint;
  ModeButton.Tint = tint;
}

void MusicMenu::Unfocus() {
  if (!IsFocused) return;
  StopMusic();
  Audio::Channels[Audio::AC_BGM0]->Play("bgm", 101, true, 0.0f);
  Audio::PlayInGroup(Audio::ACG_SE, "sysse", 3, false, 0);
  LibrarySubmenu::Unfocus();
}

void MusicMenu::Hide() {
  if (CurrentlyFocusedElement) CurrentlyFocusedElement = nullptr;
  MainItems.MoveTo(glm::vec2(0, 0));
  LibrarySubmenu::Hide();
}

void MusicMenu::UpdateInput(float dt) {
  using namespace Vm::Interface;
  if (State == Shown && IsFocused) {
    MainItems.UpdateInput(dt);
    if (PADinputButtonWentDown & PADcustom[17]) {
      StopMusic();
    }

    if (PADinputButtonWentDown & PADcustom[18]) {
      ++PlayMode;
    }
    ModeButton.UpdateInput(dt);

    constexpr float moveAnimationTime = 0.3f;

    const auto& libraryMenu = Profile::CCLCC::LibraryMenu::Get();
    if (Input::TouchHeldDown) {
      const float dy = Input::CurMousePos.y - Input::PrevMousePos.y;
      MainItems.Move({0.0f, dy});
      BGWidget.Move({0.0f, dy});
      QueuedMove.reset();
    } else if (WasTouchHeldDown) {
      const float totalDragY = Input::CurMousePos.y - Input::InitMousePos.y;
      const float height = libraryMenu.MusicButtonBounds.Height;
      const int steps = static_cast<int>(std::round(totalDragY / height));
      const float leftover = totalDragY - steps * height;

      MainItems.Move({0.0f, -leftover});
      BGWidget.Move({0.0f, -leftover});
      for (int i = 0; i < std::abs(steps); ++i)
        AdvanceFocus(steps < 0 ? FocusDirection::FDIR_UP
                               : FocusDirection::FDIR_DOWN);
    }
    WasTouchHeldDown = Input::TouchHeldDown;

    const uint32_t btnUp = PADcustom[0];
    const uint32_t btnDown = PADcustom[1];
    const bool upScroll = Input::MouseWheelDeltaY > 0;
    const bool downScroll = Input::MouseWheelDeltaY < 0;

    const uint32_t directionShouldFire =
        PADinputButtonRepeatDown & (btnUp | btnDown);
    const bool directionMovement =
        (bool)(directionShouldFire & btnUp || upScroll) ^
        (bool)(directionShouldFire & btnDown || downScroll);

    if ((PADinputButtonWentDown & (btnUp | btnDown)) != 0) HoldTimer = 0.0f;
    if (directionShouldFire) HoldTimer += dt;

    if (directionMovement) {
      const bool dirDown = directionShouldFire & btnDown || downScroll;
      QueuedMove =
          (dirDown ? FocusDirection::FDIR_DOWN : FocusDirection::FDIR_UP);
    } else if (TurboMoved) {
      QueuedMove.reset();
    }

    if (QueuedMove.has_value() &&
        (MainItems.MoveAnimation.State != AnimationState::Playing &&
         BGWidget.MoveAnimation.State != AnimationState::Playing)) {
      float deltaY = 0;
      const bool dirDown = *QueuedMove == FocusDirection::FDIR_DOWN;
      deltaY += dirDown ? libraryMenu.MusicButtonBounds.Height
                        : -libraryMenu.MusicButtonBounds.Height;
      TurboMoved = (HoldTimer > libraryMenu.MusicDirectionalHoldTime) ||
                   upScroll || downScroll;
      const float animationSpeed =
          TurboMoved ? libraryMenu.MusicDirectionalFocusTimeInterval
                     : moveAnimationTime;

      MainItems.Move({0.0f, -deltaY}, animationSpeed);
      BGWidget.Move({0.0f, -deltaY}, animationSpeed);
      if (dirDown)
        AdvanceFocus(FocusDirection::FDIR_DOWN);
      else
        AdvanceFocus(FocusDirection::FDIR_UP);
      QueuedMove.reset();
    }
  }
}

void MusicBGs::Move(glm::vec2 relativePos) {
  const auto maxY =
      Profile::CCLCC::LibraryMenu::Get().MusicItemsBackgroundRepeatHeight;
  const float sum = Bounds.Y + relativePos.y;
  float newY = sum;
  if (relativePos.y > 0 &&
      newY >
          maxY - Profile::CCLCC::LibraryMenu::Get().MusicButtonBounds.Height) {
    newY -= maxY;
  } else if (relativePos.y < 0 &&
             newY <
                 -Profile::CCLCC::LibraryMenu::Get().MusicButtonBounds.Height) {
    newY += maxY;
  }

  const float yDiff = (newY - Bounds.Y);
  Widget::Move({relativePos.x, yDiff});
}

void MusicBGs::Render() {
  const auto& libraryMenu = Profile::CCLCC::LibraryMenu::Get();
  glm::vec2 topSplitPos{libraryMenu.MusicRenderingBounds.X,
                        libraryMenu.MusicRenderingBounds.Y + Bounds.Y -
                            libraryMenu.MusicItemsBackgroundRepeatHeight};
  glm::vec2 botSplitPos(libraryMenu.MusicRenderingBounds.X,
                        libraryMenu.MusicRenderingBounds.Y + Bounds.Y);
  Renderer->DrawSprite(libraryMenu.MusicItemsBackgroundSprite, topSplitPos,
                       Tint);
  Renderer->DrawSprite(libraryMenu.MusicItemsBackgroundSprite, botSplitPos,
                       Tint);

  Renderer->DrawSprite(libraryMenu.MusicItemsOverlaySprite, topSplitPos, Tint);
  Renderer->DrawSprite(libraryMenu.MusicItemsOverlaySprite, botSplitPos, Tint);
}

void MusicMenu::Render() {
  if (State == Hidden) return;

  BGWidget.Render();
  LibrarySubmenu::Render();
  Renderer->DrawSprite(
      Profile::CCLCC::LibraryMenu::Get().MusicNowPlayingNotificationSprite,
      Profile::CCLCC::LibraryMenu::Get().MusicNowPlayingNotificationPos,
      glm::vec4{glm::vec3{1.0f}, NowPlayingFadeAnimation.Progress});
  NowPlayingTrackName.Render();
  ModeButton.Render();
}

void MusicMenu::PlayTrack(size_t index) {
  const auto& libraryMenu = Profile::CCLCC::LibraryMenu::Get();
  if (index >= libraryMenu.MusicPlayIds.size()) return;
  if (CurrentlyPlayingBtn) {
    CurrentlyPlayingBtn->Selected = false;
    CurrentlyPlayingBtn = nullptr;
  }
  CurrentlyPlayingBtn =
      static_cast<MusicTrackButton*>(MainItems.Children[index]);
  CurrentlyPlayingBtn->Selected = true;
  NowPlayingFadeAnimation.StartIn();

  const glm::vec2 playingNamePos =
      libraryMenu.MusicNowPlayingNotificationPos +
      libraryMenu.MusicNowPlayingNotificationTrackOffset;
  NowPlayingTrackName.SetText(
      Vm::ScriptGetTextTableStrAddress(libraryMenu.MusicStringTableId,
                                       (uint32_t)(2 * index + 6)),
      playingNamePos,
      (float)libraryMenu.MusicNowPlayingNotificationTrackFontSize,
      RendererOutlineMode::None,
      {libraryMenu.MusicNowPlayingTextColor,
       libraryMenu.MusicNowPlayingTextOutlineColor});
  NowPlayingTrackName.Show();
  Audio::Channels[Audio::AC_BGM0]->Play("bgm", libraryMenu.MusicPlayIds[index],
                                        false, 0.0f);
}

void MusicMenu::ResetShuffle() {
  static std::random_device randomDevice{};
  if (PlayMode == Profile::CCLCC::LibraryMenu::MusicMenuPlayingMode::Shuffle) {
    ShuffleTrackIndices.clear();
    for (size_t i = 0;
         i < Profile::CCLCC::LibraryMenu::Get().MusicPlayIds.size(); ++i) {
      if (static_cast<MusicTrackButton*>(MainItems.Children[i])->IsLocked)
        continue;
      ShuffleTrackIndices.push_back(i);
    }
    std::shuffle(ShuffleTrackIndices.begin(), ShuffleTrackIndices.end(),
                 std::mt19937{randomDevice()});
  }
}
}  // namespace CCLCC
}  // namespace UI
}  // namespace Impacto