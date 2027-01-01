#include "backlogmenu.h"

#include <limits>

#include "ui.h"
#include "../profile/game.h"
#include "../userconfig.h"
#include "../profile/vm.h"
#include "../renderer/renderer.h"
#include "../mem.h"
#include "../vm/interface/input.h"
#include "../profile/scriptvars.h"
#include "../profile/scriptinput.h"
#include "../profile/dialogue.h"
#include "../profile/configsystem.h"
#include "../profile/ui/backlogmenu.h"
#include "../profile/ui/systemmenu.h"
#include "../profile/games/mo6tw/backlogmenu.h"
#include "../profile/games/cc/backlogmenu.h"
#include "../profile/games/cclcc/systemmenu.h"
#include "../inputsystem.h"
#include "../io/vfs.h"
#include "../audio/audiosystem.h"

#include "widgets/cc/backlogentry.h"
#include "widgets/chlcc/backlogentry.h"

namespace Impacto {
namespace UI {

using namespace Impacto::Profile::ScriptVars;
using namespace Impacto::Profile::ScriptInput;
using namespace Impacto::Vm::Interface;

using namespace Impacto::UI::Widgets;

template <typename EntryType>
void BacklogMenu<EntryType>::MenuButtonOnClick(Widgets::BacklogEntry* target) {
  if (target->AudioId.has_value()) {
    const float volume =
        Profile::ConfigSystem::VoiceMuted[target->CharacterId]
            ? 0.0f
            : Profile::ConfigSystem::VoiceVolume[target->CharacterId];
    Audio::Channels[Audio::AC_REV]->SetVolume(volume);
    Audio::Channels[Audio::AC_REV]->Play("voice", *target->AudioId, false,
                                         0.0f);
  }
}

template <typename EntryType>
BacklogMenu<EntryType>::BacklogMenu()
    : Entries(Profile::BacklogMenu::Get().MaxEntryCount),
      ItemsHeight(Profile::BacklogMenu::Get().EntryYPadding),
      MainScrollbar(0, Profile::BacklogMenu::Get().ScrollbarPosition, 0.0f,
                    1.0f, &PageY, SBDIR_VERTICAL,
                    Profile::BacklogMenu::Get().ScrollbarTrack,
                    Profile::BacklogMenu::Get().ScrollbarThumb, glm::vec2(0),
                    Profile::BacklogMenu::Get().ScrollbarThumbLength,
                    Profile::BacklogMenu::Get().RenderingBounds, -5000) {
  InputConfig = InputRate::RepeatFast;

  MainScrollbar.Enabled = false;
  MainScrollbar.SetScrollAreaBounds(Profile::BacklogMenu::Get().HoverBounds);

  FadeAnimation.Direction = AnimationDirection::In;
  FadeAnimation.LoopMode = AnimationLoopMode::Stop;
  FadeAnimation.DurationIn = Profile::BacklogMenu::Get().FadeInDuration;
  FadeAnimation.DurationOut = Profile::BacklogMenu::Get().FadeOutDuration;
}

template <typename EntryType>
void BacklogMenu<EntryType>::Show() {
  if (State != Shown) {
    if (State != Showing) FadeAnimation.StartIn();
    State = Showing;

    for (auto& entry : Entries) {
      entry.Show();
    }

    if (CurrentlyFocusedElement) CurrentlyFocusedElement->HasFocus = false;
    if (!Entries.empty()) {
      CurrentlyFocusedElement = &Entries.front();
      CurrentlyFocusedElement->HasFocus = true;
    } else {
      CurrentlyFocusedElement = nullptr;
    }

    if (UI::FocusedMenu != nullptr) {
      LastFocusedMenu = UI::FocusedMenu;
      LastFocusedMenu->IsFocused = false;
    }
    UI::FocusedMenu = this;

    ResetPADHoldTimer(PAD1UP | PAD1DOWN | PAD1RIGHT | PAD1LEFT);

    // Set scrollbar back to default position
    if (ItemsHeight > Profile::BacklogMenu::Get().RenderingBounds.Height) {
      PageY = MainScrollbar.EndValue;
      MainScrollbar.Update(0.0f);
      MoveEntriesBottomTo(std::min(
          Profile::BacklogMenu::Get().RenderingBounds.Top() + ItemsHeight,
          Profile::BacklogMenu::Get().RenderingBounds.Bottom()));
    }
  }
}

template <typename EntryType>
void BacklogMenu<EntryType>::Hide() {
  if (State != Hidden) {
    if (State != Hiding) FadeAnimation.StartOut();
    State = Hiding;

    if (LastFocusedMenu != nullptr) {
      UI::FocusedMenu = LastFocusedMenu;
      LastFocusedMenu->IsFocused = true;
    } else {
      UI::FocusedMenu = nullptr;
    }
  }
}

template <typename EntryType>
void BacklogMenu<EntryType>::MoveEntriesBottomTo(const float yPosition) {
  if (Entries.empty()) return;

  const BacklogEntry& newestEntry = Entries.front();
  const glm::vec2 offset = {
      0.0f, yPosition - (newestEntry.Bounds.Bottom() +
                         Profile::BacklogMenu::Get().EntryYPadding)};

  for (auto& entry : Entries) {
    entry.Move(offset);
  }
}

static bool IsBeyondShiftedHoverBounds(const Widget* el, float delta, bool up) {
  if (up)
    return el->Bounds.Y < Profile::BacklogMenu::Get().HoverBounds.Y + delta;

  return el->Bounds.Bottom() >
         Profile::BacklogMenu::Get().HoverBounds.Bottom() + delta;
}

template <typename EntryType>
void BacklogMenu<EntryType>::UpdatePageUpDownInput(float dt) {
  const uint32_t shouldFire =
      Vm::Interface::PADinputButtonRepeatDown & (PAD1LEFT | PAD1RIGHT);

  const bool move =
      (bool)(shouldFire & PAD1LEFT) ^ (bool)(shouldFire & PAD1RIGHT);
  if (!move) {
    if (shouldFire) ResetPADHoldTimer(PAD1LEFT | PAD1RIGHT);
    return;
  }

  const FocusDirection dir = (shouldFire & PAD1LEFT) ? FDIR_UP : FDIR_DOWN;

  if (MainScrollbar.Enabled) {
    const float delta = (dir == FDIR_UP)
                            ? Profile::BacklogMenu::Get().PageUpDownHeight
                            : -Profile::BacklogMenu::Get().PageUpDownHeight;
    PageY += delta;
    MainScrollbar.ClampValue();

    CurrentlyFocusedElement->HasFocus = false;
    Widget* nextEl = CurrentlyFocusedElement->GetFocus(dir);
    while (nextEl &&
           IsBeyondShiftedHoverBounds(nextEl, delta, dir == FDIR_UP)) {
      CurrentlyFocusedElement = nextEl;
      nextEl = CurrentlyFocusedElement->GetFocus(dir);
    }

  } else {
    CurrentlyFocusedElement->HasFocus = false;
    CurrentlyFocusedElement =
        (dir == FDIR_UP) ? &Entries.back() : &Entries.front();
  }

  CurrentlyFocusedElement->HasFocus = true;
}

static bool InVerticalHoverBounds(const Widget* entry) {
  if (entry == nullptr) return false;

  return (Profile::BacklogMenu::Get().HoverBounds.Y <= entry->Bounds.Y &&
          entry->Bounds.Y + entry->Bounds.Height <=
              Profile::BacklogMenu::Get().HoverBounds.Y +
                  Profile::BacklogMenu::Get().HoverBounds.Height);
}

template <typename EntryType>
void BacklogMenu<EntryType>::UpdateScrollingInput(float dt) {
  const uint32_t held = PADinputButtonIsDown & (PAD1DOWN | PAD1UP);
  const bool padScrolling = (bool)(held & PAD1DOWN) ^ (bool)(held & PAD1UP);
  if (!padScrolling) return;

  FocusDirection dir = (held & PAD1DOWN) ? FDIR_DOWN : FDIR_UP;

  const Widget* nextEl = CurrentlyFocusedElement->GetFocus(dir);
  const bool focusOnEdge = !InVerticalHoverBounds(nextEl);

  // Gradual scrolling
  const auto& backlogMenu = Profile::BacklogMenu::Get();
  if (MainScrollbar.Enabled && focusOnEdge) {
    PageY += (dir == FDIR_UP) ? backlogMenu.ScrollingSpeed * dt
                              : -backlogMenu.ScrollingSpeed * dt;
    MainScrollbar.ClampValue();
  }

  const uint32_t shouldFire = PADinputButtonRepeatDown & (PAD1DOWN | PAD1UP);

  if (focusOnEdge) {
    if (nextEl) {
      const float excess = (dir == FDIR_UP)
                               ? backlogMenu.HoverBounds.Y - nextEl->Bounds.Y
                               : nextEl->Bounds.Y + nextEl->Bounds.Height -
                                     backlogMenu.HoverBounds.Y -
                                     backlogMenu.HoverBounds.Height;
      if (excess < backlogMenu.ScrollingSpeed * dt) AdvanceFocus(dir);
    }
  } else {
    ImpLog(LogLevel::Trace, LogChannel::General, "Should Fire: {}", shouldFire);
    if ((shouldFire & PAD1UP) ^ (shouldFire & PAD1DOWN)) {
      dir = (shouldFire & PAD1DOWN) ? FDIR_DOWN : FDIR_UP;
      AdvanceFocus(dir);
    }
  }
  if (((shouldFire & PAD1UP) ^ (shouldFire & PAD1DOWN)) == 0 && shouldFire) {
    ResetPADHoldTimer(PAD1DOWN | PAD1UP);
  }
}

template <typename EntryType>
void BacklogMenu<EntryType>::UpdateInput(float dt) {
  if (!Entries.empty()) {
    MainScrollbar.UpdateInput(dt);
    UpdatePageUpDownInput(dt);
    UpdateScrollingInput(dt);
  }

  if (State != Shown || !IsFocused) return;

  if (!MainScrollbar.IsScrollHeld()) {
    for (auto& entry : Entries) {
      entry.UpdateInput(dt);

      entry.Hovered &=
          entry.Bounds.Intersects(Profile::BacklogMenu::Get().HoverBounds);
      if (entry.Hovered &&
          (Input::CurrentInputDevice == Input::Device::Mouse ||
           Input::CurrentInputDevice == Input::Device::Touch)) {
        CurrentlyFocusedElement->HasFocus = false;
        CurrentlyFocusedElement = &entry;
        CurrentlyFocusedElement->HasFocus = true;
      }
    }
  }

  if (UserConfig::EnhancementsSettings.CloseBacklogWhenReachedEnd) {
    constexpr float ScrollCloseTimerDuration = 0.2f;

    constexpr float epsilon = std::numeric_limits<float>::epsilon();
    const bool atBottomNow =
        !MainScrollbar.Enabled || (PageY <= (MainScrollbar.EndValue + epsilon));

    if (atBottomNow) {
      const bool scrollingDown = Input::MouseWheelDeltaY < 0;

      if (scrollingDown) {
        // Cooldown timer so it doesn't immediately close once the user hits
        // the bottom using a non-smooth mousewheel
        if (ScrollCloseTimer == 0.0f) {
          Vm::Interface::PADinputMouseWentDown |= Vm::Interface::PADcustom[6];
        } else {
          ScrollCloseTimer = ScrollCloseTimerDuration;
        }

      } else {
        ScrollCloseTimer = std::max(ScrollCloseTimer - dt, 0.0f);
      }
    } else {
      ScrollCloseTimer = ScrollCloseTimerDuration;
    }
  }
}

template <typename EntryType>
void BacklogMenu<EntryType>::Update(float dt) {
  if (State != Hidden && State != Shown) FadeAnimation.Update(dt);
  UpdateVisibility();
  SetFlag(SF_BACKLOG_NOLOG, Entries.empty());

  if (State != Shown || !IsFocused) return;

  UpdateInput(dt);

  if (MainScrollbar.Enabled) {
    MoveEntriesBottomTo(PageY +
                        Profile::BacklogMenu::Get().RenderingBounds.Bottom());
  }

  for (auto& entry : Entries) {
    entry.Update(dt);
  }

  MainScrollbar.Update(dt);

  // Handle entry moving out of hover bounds
  if (CurrentlyFocusedElement &&
      !InVerticalHoverBounds(CurrentlyFocusedElement)) {
    FocusDirection dir = (CurrentlyFocusedElement->Bounds.Y <
                          Profile::BacklogMenu::Get().HoverBounds.Y)
                             ? FDIR_DOWN
                             : FDIR_UP;
    Widget* newFocusedElement = CurrentlyFocusedElement->GetFocus(dir);
    while (newFocusedElement && !InVerticalHoverBounds(newFocusedElement))
      newFocusedElement = newFocusedElement->GetFocus(dir);

    CurrentlyFocusedElement->Hovered = false;
    CurrentlyFocusedElement->HasFocus = false;
    CurrentlyFocusedElement = newFocusedElement;
    if (newFocusedElement != nullptr) newFocusedElement->HasFocus = true;
  }
}

template <typename EntryType>
void BacklogMenu<EntryType>::RenderHighlight(const glm::vec2 offset) const {
  const auto& backlogMenu = Profile::BacklogMenu::Get();
  if (backlogMenu.EntryHighlightLocation ==
          Profile::BacklogMenu::EntryHighlightLocationType::None ||
      CurrentlyFocusedElement == nullptr ||
      !backlogMenu.RenderingBounds.Intersects(CurrentlyFocusedElement->Bounds))
    return;

  RectF pos;
  const BacklogEntry& el = *static_cast<BacklogEntry*>(CurrentlyFocusedElement);

  switch (backlogMenu.EntryHighlightLocation) {
    default:
    case Profile::BacklogMenu::EntryHighlightLocationType::BottomLeftOfEntry: {
      const float pageWidth =
          TextModesInfo[Profile::Dialogue::Get().REVMessageModeIdx]
              .MaxLineWidth;
      pos = RectF(el.Bounds.X,
                  el.Bounds.Y + el.Bounds.Height -
                      backlogMenu.EntryHighlight.ScaledHeight(),
                  pageWidth, backlogMenu.EntryHighlight.ScaledHeight());
    } break;
    case Profile::BacklogMenu::EntryHighlightLocationType::TopLineLeftOfScreen:
      pos = RectF(
          0.0f,
          el.Page.Glyphs[0].DestRect.Y - backlogMenu.EntryHighlightPadding,
          backlogMenu.EntryHighlight.ScaledWidth(),
          backlogMenu.EntryHighlight.ScaledHeight());
      break;
    case Profile::BacklogMenu::EntryHighlightLocationType::AllLinesLeftOfScreen:
      pos = RectF(0.0f, el.Bounds.Y - backlogMenu.EntryHighlightPadding,
                  backlogMenu.EntryHighlight.ScaledWidth(),
                  el.Bounds.Height + backlogMenu.EntryHighlightPadding * 2);
      break;
  }

  pos.X += backlogMenu.EntryHighlightOffset.x;
  pos.Y += backlogMenu.EntryHighlightOffset.y;

  float opacity = glm::smoothstep(0.0f, 1.0f, FadeAnimation.Progress);
  Renderer->DrawSprite(backlogMenu.EntryHighlight, pos + offset,
                       glm::vec4(1.0f, 1.0f, 1.0f, opacity));
}

template <typename EntryType>
void BacklogMenu<EntryType>::Render() {}

template <typename EntryType>
void BacklogMenu<EntryType>::AddMessage(Vm::BufferOffsetContext scrCtx,
                                        std::optional<int> audioId,
                                        int characterId) {
  if (GetFlag(SF_REVADDDISABLE)) return;

  auto onClick = [this](auto* btn) { return MenuButtonOnClick(btn); };

  const auto& backlogMenu = Profile::BacklogMenu::Get();
  const glm::vec2 entryPos =
      Entries.empty()
          ? backlogMenu.EntriesStart
          : glm::vec2(backlogMenu.EntriesStart.x,
                      Entries.front().Page.Glyphs.back().DestRect.Bottom() +
                          backlogMenu.EntryYPadding);

  if (Entries.full()) {
    ItemsHeight -= Entries.back().Bounds.Height + backlogMenu.EntryYPadding;
  }

  EntryType* const previousEntry = Entries.empty() ? nullptr : &Entries.front();

  Entries.push_front(EntryType(scrCtx, audioId, characterId, entryPos));
  EntryType& backlogEntry = Entries.front();
  backlogEntry.OnClickHandler = onClick;

  ItemsHeight += backlogEntry.Bounds.Height + backlogMenu.EntryYPadding;

  if (previousEntry != nullptr) {
    backlogEntry.SetFocus(previousEntry, FDIR_UP);
    previousEntry->SetFocus(&backlogEntry, FDIR_DOWN);
  }
  Entries.back().SetFocus(nullptr, FDIR_UP);

  if (ItemsHeight > backlogMenu.RenderingBounds.Height) {
    MainScrollbar.StartValue = ItemsHeight - backlogMenu.RenderingBounds.Height;
    MainScrollbar.EndValue = 0.0f;
    MainScrollbar.Enabled = true;
    PageY = MainScrollbar.EndValue;

    MoveEntriesBottomTo(backlogMenu.RenderingBounds.Bottom());
  } else {
    MainScrollbar.StartValue = 0.0f;
    MainScrollbar.EndValue = 1.0f;
    MainScrollbar.Enabled = false;
    PageY = MainScrollbar.StartValue;
  }
}

template <typename EntryType>
void BacklogMenu<EntryType>::Clear() {
  Entries.clear();

  PageY = 0.0f;
  ItemsHeight = Profile::BacklogMenu::Get().EntryYPadding;

  MainScrollbar.StartValue = 0.0f;
  MainScrollbar.EndValue = 1.0f;
  MainScrollbar.Enabled = false;
  MainScrollbar.Update(0.0f);
}

template class BacklogMenu<Widgets::BacklogEntry>;
template class BacklogMenu<Widgets::CC::BacklogEntry>;
template class BacklogMenu<Widgets::CHLCC::BacklogEntry>;

}  // namespace UI
}  // namespace Impacto