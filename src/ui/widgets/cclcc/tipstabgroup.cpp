#include "tipstabgroup.h"

#include "../../../renderer/renderer.h"
#include "../../../profile/dialogue.h"
#include "../../../profile/ui/tipsmenu.h"
#include "../../../profile/games/cclcc/tipsmenu.h"
#include "../../../inputsystem.h"
#include "../../../audio/audiosystem.h"
#include "../../../vm/interface/input.h"
#include "../../../ui/ui.h"
#include "../../../text/text.h"
#include "../../../vm/vm.h"
#include "../../../profile/game.h"
#include <cmath>
#include <limits>

namespace Impacto {
namespace UI {
namespace Widgets {
namespace CCLCC {

using namespace Impacto::TipsSystem;
using namespace Impacto::UI::CCLCC;

TipsTabButton::TipsTabButton(
    TipsTabType type, std::function<void(Widgets::Button*)> onClickHandler)

    : Button(
          type, Profile::CCLCC::TipsMenu::Get().TipsHighlightedTabSprite,
          Sprite(), Sprite(),
          Profile::CCLCC::TipsMenu::Get().TipsTabNameDisplay +
              glm::vec2(
                  type *
                      Profile::CCLCC::TipsMenu::Get().TipsHighlightedTabAdder,
                  0)) {
  OnClickHandler = std::move(onClickHandler);
  NormalSprite.Bounds.X +=
      type * Profile::CCLCC::TipsMenu::Get().TipsHighlightedTabAdder;
}

void TipsTabButton::Reset() {
  Bounds.X = Profile::CCLCC::TipsMenu::Get().TipsTabNameDisplay.x +
             Id * Profile::CCLCC::TipsMenu::Get().TipsHighlightedTabAdder;
  Bounds.Y = Profile::CCLCC::TipsMenu::Get().TipsTabNameDisplay.y;
}

void TipsTabButton::UpdateInput(float dt) {
  using namespace Impacto::Vm::Interface;

  if (!Enabled) return;
  const bool useCursor = (Input::CurrentInputDevice == Input::Device::Mouse ||
                          Input::CurrentInputDevice == Input::Device::Touch);
  if (useCursor && Input::PrevMousePos != Input::CurMousePos) {
    Hovered = Bounds.ContainsPoint(Input::CurMousePos);
  }

  if (OnClickHandler && HasFocus && Hovered &&
      ((Vm::Interface::PADinputMouseWentDown & Vm::Interface::PAD1A) ||
       Input::TouchTapCount == 1)) {
    OnClickHandler(this);
  }
}

TipsTabGroup::TipsTabGroup(
    TipsTabType type, std::function<void(Widgets::Button*)> tabClickHandler,
    std::function<void(Widgets::Button*)> tipClickHandler)
    : TipsEntriesGroup(this),
      TabName(type, tabClickHandler),
      Type(type),
      TipClickHandler(tipClickHandler) {
  TipsEntriesGroup.WrapFocus = true;

  const auto& tipsMenu = Profile::CCLCC::TipsMenu::Get();
  TipsScrollStartPos = {tipsMenu.TipsScrollEntriesX, tipsMenu.TipsScrollYStart};

  TipsScrollTrackBounds = {tipsMenu.TipsScrollThumbSprite.Bounds.Width,
                           tipsMenu.TipsScrollYEnd - tipsMenu.TipsScrollYStart};
  EntriesPerPage =
      (int)std::ceil(tipsMenu.TipsTabBounds.Height / GetEntryStride());
}

void TipsTabGroup::UpdatePageInput(float dt) {
  using namespace Vm::Interface;
  if (IsFocused) {
    auto prevEntry = CurrentlyFocusedElement;
    TipsEntriesScrollbar->UpdateInput(dt);
    if ((PADinputMouseWentDown & PAD1A) &&
        TipsEntriesScrollbar->IsScrollHeld()) {
      Audio::PlayInGroup(Audio::ACG_SE, "sysse", 2, false, 0);
    }

    auto checkScrollBounds = [&]() {
      return !Profile::CCLCC::TipsMenu::Get().TipsTabBounds.Contains(
          CurrentlyFocusedElement->Bounds);
    };

    const uint32_t btnUp = PADcustom[28];
    const uint32_t btnDown = PADcustom[29];
    const uint32_t btnLeft = PADcustom[30];
    const uint32_t btnRight = PADcustom[31];

    const uint32_t directionShouldFire =
        PADinputButtonRepeatDown & (btnUp | btnDown);
    const bool pageButtonDown = PADinputButtonIsDown & (btnLeft | btnRight);
    const bool directionMovement =
        !pageButtonDown && ((bool)(directionShouldFire & btnUp) ^
                            (bool)(directionShouldFire & btnDown));

    if (directionMovement) {
      if (directionShouldFire & btnDown) {
        AdvanceFocus(FDIR_DOWN);
        if (CurrentlyFocusedElement != prevEntry && checkScrollBounds()) {
          if (CurrentlyFocusedElement == TipsEntriesGroup.Children.front()) {
            ScrollPosY = 0;
          } else {
            ScrollPosY += GetEntryStride();
          }
        }
      } else {
        AdvanceFocus(FDIR_UP);
        if (CurrentlyFocusedElement != prevEntry && checkScrollBounds()) {
          if (CurrentlyFocusedElement == TipsEntriesGroup.Children.back()) {
            ScrollPosY = TipsEntriesScrollbar->EndValue;
          } else {
            ScrollPosY -= GetEntryStride();
          }
        }
      }
    }

    const uint32_t pageUpDownShouldFire =
        PADinputButtonRepeatDown & (btnLeft | btnRight);
    const bool pageMovement = (bool)(pageUpDownShouldFire & btnRight) ^
                              (bool)(pageUpDownShouldFire & btnLeft);

    if (pageMovement) {
      if (pageUpDownShouldFire & btnRight) {
        AdvanceFocus(FDIR_RIGHT);
        if (CurrentlyFocusedElement != prevEntry) {
          if (checkScrollBounds())
            ScrollPosY += GetEntryStride() * EntriesPerPage;
        } else if (CurrentlyFocusedElement ==
                   TipsEntriesGroup.Children.back()) {
          CurrentlyFocusedElement->HasFocus = false;
          CurrentlyFocusedElement = TipsEntriesGroup.Children.front();
          CurrentlyFocusedElement->HasFocus = true;
          if (checkScrollBounds()) {
            ScrollPosY = 0;
          }
        } else {
          CurrentlyFocusedElement->HasFocus = false;
          CurrentlyFocusedElement = TipsEntriesGroup.Children.back();
          CurrentlyFocusedElement->HasFocus = true;
          if (checkScrollBounds()) {
            ScrollPosY = TipsEntriesScrollbar->EndValue;
          }
        }
      } else {
        AdvanceFocus(FDIR_LEFT);
        if (CurrentlyFocusedElement != prevEntry) {
          if (checkScrollBounds())
            ScrollPosY -= GetEntryStride() * EntriesPerPage;
        } else if (CurrentlyFocusedElement ==
                   TipsEntriesGroup.Children.front()) {
          CurrentlyFocusedElement->HasFocus = false;
          CurrentlyFocusedElement = TipsEntriesGroup.Children.back();
          CurrentlyFocusedElement->HasFocus = true;
          if (checkScrollBounds()) {
            ScrollPosY = TipsEntriesScrollbar->EndValue;
          }
        } else {
          CurrentlyFocusedElement->HasFocus = false;
          CurrentlyFocusedElement = TipsEntriesGroup.Children.front();
          CurrentlyFocusedElement->HasFocus = true;
          if (checkScrollBounds()) {
            ScrollPosY = 0;
          }
        }
      }
    }
  }
}

void TipsTabGroup::Update(float dt) {
  TabName.Enabled = true;
  TabName.Update(dt);
  TabName.UpdateInput(dt);
  if (State == Hidden) {
    TipsEntriesGroup.Enabled = false;
    // Inverting since we want buttons to be clickable when the tab is not
    // shown
    TabName.HasFocus = true;
  } else {
    TipsEntriesGroup.Enabled = true;
    TabName.HasFocus = false;
    TipsEntriesGroup.Update(dt);

    float oldScrollPosY = ScrollPosY;
    UpdatePageInput(dt);
    if (TipsEntriesScrollbar) {
      TipsEntriesScrollbar->Update(dt);
      TipsEntriesScrollbar->UpdateInput(dt);
      if (oldScrollPosY != ScrollPosY) {
        float delta = oldScrollPosY - ScrollPosY;
        // taken from CHLCC
        if (std::fmod(std::abs(delta), GetEntryStride()) >
            std::numeric_limits<float>::epsilon()) {
          const float newDelta =
              std::round(delta / GetEntryStride()) * GetEntryStride();
          ScrollPosY = oldScrollPosY - newDelta;
          delta = newDelta;
        }
        TipsEntriesGroup.Move({0, delta});

        if (TipsEntriesScrollbar->IsScrollHeld() && CurrentlyFocusedElement) {
          // advance focus during drag
          FocusDirection dir = (delta < 0) ? FDIR_DOWN : FDIR_UP;
          int steps = static_cast<int>(std::abs(delta) / GetEntryStride());
          for (int i = 0; i < steps; i++) {
            AdvanceFocus(dir);
          }
        }
      }

      if (!TipsEntriesScrollbar->IsScrollHeld())
        TipsEntriesGroup.UpdateInput(dt);

      if (oldScrollPosY != ScrollPosY &&
          Input::CurrentInputDevice == Input::Device::Mouse &&
          (Input::MouseWheelDeltaY != 0 ||
           TipsEntriesScrollbar->IsScrollHeld())) {
        for (auto* entry : TipsEntryButtons) {
          entry->PrevFocusState = entry->HasFocus;
        }
      }
    }
  }
}

void TipsTabGroup::Render() {
  if (State == Hidden) return;

  TabName.Tint = Tint;
  TabName.Render();
  TipsEntriesGroup.Tint = Tint;
  TipsEntriesGroup.Render();
  TipsEntriesScrollbar->Tint = Tint;
  TipsEntriesScrollbar->Render();
}

void TipsTabGroup::UpdateTipsEntries(std::vector<int> const& SortedTipIds) {
  auto tipsFilterPredicate = [&](TipsSystem::TipsDataRecord const& record) {
    switch (Type) {
      case TipsTabType::AllTips:
        return true;
      case TipsTabType::UnlockedTips:
        return !record.IsLocked;
      case TipsTabType::UnreadTips:
        return record.IsUnread && !record.IsLocked;
      case TipsTabType::NewTips:
        return record.IsNew && !record.IsLocked;
    }

    throw std::runtime_error(fmt::format(
        "Tried to update unimplemented tips tab type {}", (int)Type));
  };

  int sortIndex = 1;
  TipsEntriesGroup.Clear();
  TipsEntryButtons.clear();
  const auto& tipsMenu = Profile::CCLCC::TipsMenu::Get();
  for (auto& tipId : SortedTipIds) {
    auto& record = *TipsSystem::GetTipRecord(tipId);
    if (!tipsFilterPredicate(record)) {
      sortIndex++;
      continue;
    }
    bool dispNew = record.IsNew && !record.IsLocked;
    RectF buttonBounds = tipsMenu.TipsEntryBounds;
    buttonBounds.Y += TipsEntryButtons.size() * GetEntryStride();
    TipsEntryButton* button =
        new TipsEntryButton(tipId, sortIndex++, buttonBounds,
                            tipsMenu.TipsHighlightedSprite, dispNew);
    button->OnClickHandler = TipClickHandler;
    TipsEntriesGroup.Add(button, FDIR_DOWN);
    TipsEntryButtons.push_back(button);
    if (Type == TipsTabType::NewTips) {
      TipsSystem::SetTipNewState(tipId, false);
    }
  }

  for (int i = 0;
       i < static_cast<int>(TipsEntriesGroup.Children.size()) - EntriesPerPage;
       i++) {
    TipsEntriesGroup.Children[i]->SetFocus(
        TipsEntriesGroup.Children[i + EntriesPerPage], FDIR_RIGHT);
    TipsEntriesGroup.Children[i + EntriesPerPage]->SetFocus(
        TipsEntriesGroup.Children[i], FDIR_LEFT);
  }

  auto roundUpMultiple = [](float numToRound, float multiple) {
    return std::ceil(numToRound / multiple) * multiple;
  };
  int scrollDistance =
      (int)(GetEntryStride() * TipsEntryButtons.size() -
            roundUpMultiple(tipsMenu.TipsTabBounds.Height, GetEntryStride()));

  TipsEntriesScrollbar = std::make_unique<Scrollbar>(
      0, TipsScrollStartPos, 0.0f, std::max(0.0f, (float)scrollDistance),
      &ScrollPosY, SBDIR_VERTICAL, tipsMenu.TipsScrollThumbSprite,
      TipsScrollTrackBounds, tipsMenu.TipsScrollThumbLength,
      tipsMenu.TipsTabBounds);
  TipsEntriesScrollbar->SetScrollAreaBounds(tipsMenu.TipsTabBounds);
  TipsEntriesScrollbar->Step = GetEntryStride();
  TipsEntriesGroup.RenderingBounds = tipsMenu.TipsTabBounds;
  TipsEntriesGroup.HoverBounds = tipsMenu.TipsTabBounds;
  TabName.Reset();
}

void TipsTabGroup::Show() {
  using namespace Vm::Interface;
  if (State != Shown) {
    State = Shown;
    IsFocused = true;
    TipsEntriesGroup.Show();
    CurrentlyFocusedElement = TipsEntriesGroup.GetFocus(FDIR_DOWN);

    ResetPADHoldTimer(PADcustom[28] | PADcustom[29] | PADcustom[30] |
                      PADcustom[31]);

    if (CurrentlyFocusedElement) {
      static_cast<TipsEntryButton*>(CurrentlyFocusedElement)->PrevFocusState =
          true;
      CurrentlyFocusedElement->HasFocus = true;
    }
  }
}
void TipsTabGroup::Hide() {
  if (State != Hidden) {
    State = Hidden;
    IsFocused = false;
    TipsEntriesGroup.Move({0, ScrollPosY});
    ScrollPosY = 0.0f;
    TipsEntriesGroup.Hide();
  }
}

void TipsTabGroup::Move(glm::vec2 relativePosition) {
  TabName.Move(relativePosition);
  TipsEntriesGroup.Move(relativePosition);
  TipsEntriesScrollbar->Move(relativePosition);
  TipsEntriesGroup.RenderingBounds.X += relativePosition.x;
  TipsEntriesGroup.RenderingBounds.Y += relativePosition.y;
}

void TipsTabGroup::MoveTo(glm::vec2 pos) {
  TabName.MoveTo(pos);
  TipsEntriesGroup.MoveTo(pos);
  TipsEntriesScrollbar->MoveTo(pos);
  TipsEntriesGroup.RenderingBounds.X = pos.x;
  TipsEntriesGroup.RenderingBounds.Y = pos.y;
}

}  // namespace CCLCC
}  // namespace Widgets
}  // namespace UI
}  // namespace Impacto