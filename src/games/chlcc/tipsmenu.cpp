#include "tipsmenu.h"

#include "../../renderer/renderer.h"
#include "../../mem.h"
#include "../../profile/scriptvars.h"
#include "../../profile/dialogue.h"
#include "../../profile/vm.h"
#include "../../profile/ui/tipsmenu.h"
#include "../../profile/games/chlcc/tipsmenu.h"
#include "../../profile/games/chlcc/commonmenu.h"

#include "../../data/tipssystem.h"
#include "../../vm/interface/input.h"
#include "../../ui/widgets/chlcc/tipsentrybutton.h"
#include "../../inputsystem.h"

#include <numeric>

namespace Impacto {
namespace UI {
namespace CHLCC {

using namespace Impacto::Profile::CHLCC::CommonMenu;

using namespace Impacto::Profile::TipsMenu;
using namespace Impacto::Profile::ScriptVars;

using namespace Impacto::Vm::Interface;

using namespace Impacto::UI::Widgets;
using namespace Impacto::UI::Widgets::CHLCC;

static float GetEndScroll(Group* tipsItemsGroup) {
  if (tipsItemsGroup->Children.empty() || tipsItemsGroup->Children.size() == 1)
    return 0.0f;
  const Widget* lastItem = tipsItemsGroup->Children.back();
  const float lastItemEndPos = lastItem->Bounds.Height + lastItem->Bounds.Y;
  const auto& tipsMenu = Profile::CHLCC::TipsMenu::Get();
  const float pagePos = lastItemEndPos - tipsMenu.TipsListBounds.Height -
                        tipsMenu.TipsListBounds.Y;
  if (pagePos < 0.0f) return 0.0f;
  return round(pagePos / tipsMenu.TipListYPadding) * tipsMenu.TipListYPadding;
}

void TipsMenu::HandlePageChange(Widget* cur, Widget* next) {
  if (cur != next) {
    const auto& tipsMenu = Profile::CHLCC::TipsMenu::Get();
    static_cast<Group*>(cur)->MoveTo(tipsMenu.TipsListBounds.GetPos());
    cur->Hide();
    next->Show();
    CurrentlyFocusedElement =
        static_cast<Group*>(next)->GetFirstFocusableChild();
    CurrentlyFocusedElement->HasFocus = true;
    TipsEntryScrollPos = 0.0f;
    TipsEntriesScrollbar = Scrollbar(
        0,
        {tipsMenu.TipsListBounds.X + tipsMenu.TipsListBounds.Width - 3.0f,
         tipsMenu.TipsListBounds.Y},
        0.0f, GetEndScroll(static_cast<Group*>(next)), &TipsEntryScrollPos,
        SBDIR_VERTICAL, tipsMenu.TipsScrollTrack, tipsMenu.TipsScrollThumb,
        {0.0f, -4.0f}, tipsMenu.TipsScrollThumb.ScaledHeight(),
        tipsMenu.TipsListBounds);
    TipsEntriesScrollbar->SetScrollAreaBounds(tipsMenu.TipsListBounds);
    TipsEntriesScrollbar->Step = tipsMenu.TipListYPadding;
  }
}

TipsMenu::TipsMenu()
    : CommonMenu(true),
      ItemsList(
          Widgets::CarouselDirection::CDIR_HORIZONTAL,
          [this](Widget* cur, Widget* next) { HandlePageChange(cur, next); },
          [this](Widget* cur, Widget* next) { HandlePageChange(cur, next); }),
      TipViewItems(this) {
  TipViewItems.FocusLock = false;

  TextPage.Glyphs.reserve(Profile::Dialogue::MaxPageSize);
  TextPage.Clear();

  Name = new Label();
  TipViewItems.Add(Name);

  Pronunciation = new Label();
  TipViewItems.Add(Pronunciation);

  // Tip number
  Number = new Label();
  TipViewItems.Add(Number);
  NumberText = new Label();
  TipViewItems.Add(NumberText);
  // Tip page separator
  const auto& tipsMenu = Profile::CHLCC::TipsMenu::Get();
  auto* const pageSeparator =
      new Label(tipsMenu.PageSeparatorSprite, tipsMenu.PageSeparatorPosition);
  TipViewItems.Add(pageSeparator);
  // Current tip page
  CurrentPage = new Label();
  CurrentPage->Bounds.SetPos(tipsMenu.CurrentPagePosition);
  TipViewItems.Add(CurrentPage);
  // Total tip pages
  TotalPages = new Label();
  TotalPages->Bounds.SetPos(tipsMenu.TotalPagesPosition);
  TipViewItems.Add(TotalPages);

  // use size from CurrentPageSprite and use Y coord from CurrentPagePos
  const glm::vec2 pageNumberSize =
      tipsMenu.CurrentPageSprites[0].Bounds.GetSize();
  RectF pagerBounds =
      RectF(tipsMenu.CurrentPagePosition.x, tipsMenu.CurrentPagePosition.y,
            pageNumberSize.x, pageNumberSize.y);
  const std::function<void(ClickArea*)> onClickPrev = [this](auto* btn) {
    return AdvanceTipPage(TipAdvanceMode::PrevClamped);
  };
  PrevPageTipClickArea = ClickArea(0, pagerBounds, onClickPrev);

  pagerBounds.X = tipsMenu.TotalPagesPosition.x;
  const std::function<void(ClickArea*)> onClickNext = [this](auto* btn) {
    return AdvanceTipPage(TipAdvanceMode::NextClamped);
  };
  NextPageTipClickArea = ClickArea(1, pagerBounds, onClickNext);

  std::ranges::copy(tipsMenu.CategoryString,
                    std::back_inserter(CategoryStringBuffer));
}

void TipsMenu::Show() {
  if (State != Shown) {
    if (State != Showing) {
      MenuTransition.StartIn();
      FromSystemMenuTransition->StartIn();
      SelectAnimation.StartIn(true);
    }
    State = Showing;
    if (UI::FocusedMenu != 0) {
      LastFocusedMenu = UI::FocusedMenu;
      LastFocusedMenu->IsFocused = false;
    }
    UI::FocusedMenu = this;
    TipsEntryScrollPos = 0.0f;
    (*ItemsList.GetCurrent())->Show();
    (*ItemsList.GetCurrent())->HasFocus = false;
    TipViewItems.Bounds = RectF{};
    TipViewItems.Show();
    if (TipsEntriesScrollbar) {
      TipsEntriesScrollbar->MoveTo(
          {Profile::CHLCC::TipsMenu::Get().TipsListBounds.X +
               Profile::CHLCC::TipsMenu::Get().TipsListBounds.Width - 3.0f,
           Profile::CHLCC::TipsMenu::Get().TipsListBounds.Y});
    }
  }
}
void TipsMenu::Hide() {
  if (State != Hidden) {
    if (State != Hiding) {
      MenuTransition.StartOut();
      FromSystemMenuTransition->StartOut();
    }
    State = Hiding;
    if (LastFocusedMenu != 0) {
      UI::FocusedMenu = LastFocusedMenu;
    } else {
      UI::FocusedMenu = 0;
    }
    IsFocused = false;
  }
}

void TipsMenu::Render() {
  if (State == Hidden) return;
  const auto& tipsMenu = Profile::CHLCC::TipsMenu::Get();
  CommonMenu::DrawSubmenu(tipsMenu.BackgroundColor, tipsMenu.CircleSprite,
                          tipsMenu.MenuTitleText, tipsMenu.MenuTitleTextAngle);
  const glm::vec2 animationOffset = MenuTransition.GetPageOffset();

  if (MenuTransition.State != AnimationState::Stopped) {
    Group* currentPage = static_cast<Group*>(*ItemsList.GetCurrent());
    const glm::vec2 pgOffset = [&] {
      glm::vec2 fOffset =
          Profile::CHLCC::TipsMenu::Get().TipsListBounds.GetPos() +
          animationOffset;
      return glm::vec2{std::round(fOffset.x),
                       std::round(fOffset.y - TipsEntryScrollPos)};
    }();
    const glm::vec2 renderBoundsOffset =
        tipsMenu.TipsListRenderBounds.GetPos() + animationOffset;
    const glm::vec2 tipsRenderBoundsOffset =
        TextModesInfo[Profile::Dialogue::TipsMessageModeIdx].WindowPos +
        animationOffset;

    currentPage->MoveTo(pgOffset);
    currentPage->RenderingBounds.X = std::round(renderBoundsOffset.x);
    currentPage->RenderingBounds.Y = std::round(renderBoundsOffset.y);
    TipViewItems.MoveTo(animationOffset);
    TextPage.MoveTo(tipsRenderBoundsOffset);
    if (TipsEntriesScrollbar) {
      const glm::vec2 scrollbarOffset =
          animationOffset +
          glm::vec2{tipsMenu.TipsListBounds.X + tipsMenu.TipsListBounds.Width,
                    tipsMenu.TipsListBounds.Y};
      TipsEntriesScrollbar->MoveTo(scrollbarOffset);
    }
  }

  DrawTipsTree();
  SelectAnimation.Draw(tipsMenu.SelectWordSprites, tipsMenu.SelectWordPos,
                       animationOffset);
  DrawLeftTitle(tipsMenu.MenuTitleText);

  if (MenuTransition.Progress > 0.34) {
    // Alpha goes from 0 to 1 in half the time
    const float alpha = std::clamp(MenuTransition.Progress * 2.0f, 0.0f, 1.0f);
    ItemsList.Tint.a = alpha;
    ItemsList.Render();
    if (CurrentlyDisplayedTipId != -1) {
      TipViewItems.Tint.a = alpha;
      TipViewItems.Render();
      TextPage.Render(alpha, RendererOutlineMode::BottomRight);
    }
    if (TipsEntriesScrollbar) {
      TipsEntriesScrollbar->Tint.a = alpha;
      TipsEntriesScrollbar->Render();
    }
  }

  DrawButtonPrompt(tipsMenu.ButtonPromptSprite, tipsMenu.ButtonPromptPosition);
}

void TipsMenu::UpdateInput(float dt) {
  if (State == Shown) {
    ItemsList.UpdateInput(dt);
    if (Input::CurrentInputDevice == Input::Device::Touch) {
      if (Input::TouchFlickRight) ItemsList.Previous();
      if (Input::TouchFlickLeft) ItemsList.Next();
    }

    TipViewItems.UpdateInput(dt);
    UpdatePageInput(dt);
    if (CurrentlyDisplayedTipId != -1) {
      if (PADinputButtonWentDown & PAD1X) {
        AdvanceTipPage(TipAdvanceMode::NextLooped);
      }

      if (Input::CurrentInputDevice == Input::Device::Mouse ||
          Input::CurrentInputDevice == Input::Device::Touch) {
        const auto& tipsMenu = Profile::CHLCC::TipsMenu::Get();
        const RectF tipBox(tipsMenu.CurrentTipBackgroundPosition.x,
                           tipsMenu.CurrentTipBackgroundPosition.y,
                           tipsMenu.CurrentTipBackgroundSprite.Bounds.Width,
                           tipsMenu.CurrentTipBackgroundSprite.Bounds.Height);

        if (tipBox.ContainsPoint(Input::CurMousePos)) {
          if (Input::MouseWheelDeltaY > 0.0f) {
            AdvanceTipPage(TipAdvanceMode::PrevClamped);
          } else if (Input::MouseWheelDeltaY < 0.0f) {
            AdvanceTipPage(TipAdvanceMode::NextClamped);
          }
        }
        if (tipBox.ContainsPoint(Input::InitMousePos)) {
          if (Input::TouchFlickDown) {
            AdvanceTipPage(TipAdvanceMode::PrevClamped);
          } else if (Input::TouchFlickUp) {
            AdvanceTipPage(TipAdvanceMode::NextClamped);
          }
        }
      }

      PrevPageTipClickArea.UpdateInput(dt);
      NextPageTipClickArea.UpdateInput(dt);
    }
  }
}

void TipsMenu::Update(float dt) {
  const int sysMenuCt = ScrWork[SW_SYSMENUCT];
  const int systemMenuCHG = ScrWork[SW_SYSTEMMENUCHG];

  if (ShouldHide(SF_TIPSMENU, State, true)) {
    Hide();
  } else if (ShouldShow(SF_TIPSMENU, State)) {
    Show();
  }

  if (MenuTransition.IsOut() && !GetFlag(SF_TIPSMENU) && systemMenuCHG == 0 &&
      (sysMenuCt == 0 || GetFlag(SF_SYSTEMMENU)) && State == Hiding) {
    State = Hidden;

    (*ItemsList.GetCurrent())->Hide();
    TipViewItems.Hide();

    for (const auto tipNewId : TipsSystem::GetNewTipsIndices()) {
      TipsSystem::SetTipNewState(tipNewId, false);
    }
    TipsSystem::GetNewTipsIndices().resize(0);
    CurrentlyDisplayedTipId = -1;
    if (LastFocusedMenu) LastFocusedMenu->IsFocused = true;
  } else if (MenuTransition.IsIn() && sysMenuCt == 10000 &&
             (systemMenuCHG == 0 || systemMenuCHG == 64) &&
             GetFlag(SF_TIPSMENU) && State == Showing) {
    State = Shown;
    IsFocused = true;
    (*ItemsList.GetCurrent())->HasFocus = true;
    AdvanceFocus(FDIR_DOWN);
  }

  if (State != Hidden) {
    MenuTransition.Update(dt);
    FromSystemMenuTransition->Update(dt);
    SelectAnimation.Update(dt);
    if (MenuTransition.Direction == AnimationDirection::Out &&
        MenuTransition.Progress <= 0.72f) {
      TitleFade.StartOut();
    } else if (MenuTransition.IsIn() &&
               (TitleFade.Direction == AnimationDirection::In ||
                TitleFade.IsOut())) {
      TitleFade.StartIn();
    }
    TitleFade.Update(dt);
    UpdateTitles(Profile::CHLCC::TipsMenu::Get().MenuTitleTextRightPosition,
                 Profile::CHLCC::TipsMenu::Get().MenuTitleTextLeftPosition);
    if (TipsEntriesScrollbar) {
      TipsEntriesScrollbar->Update(dt);
    }

    if (CurrentlyDisplayedTipId != -1) {
      PrevPageTipClickArea.Update(dt);
      NextPageTipClickArea.Update(dt);
    }
  }

  if (State == Shown) {
    UpdateInput(dt);
    ItemsList.Update(dt);
    TipViewItems.Update(dt);
  }
}

void TipsMenu::TipOnClick(Button* target) {
  auto tipEntry = static_cast<TipsEntryButton*>(target);
  if (!tipEntry->TipEntryRecord->IsLocked) {
    CurrentlyFocusedElement = target;
    SwitchToTipId(tipEntry->TipEntryRecord->Id);
  }
}

void TipsMenu::Init() {
  auto onClick = [this](auto* btn) { return TipOnClick(btn); };
  bool hasNewTips = false;
  int currentCategoryId = -1;

  // String of characters by which tips are sorted, taken from _system script
  const auto& tipsMenu = Profile::CHLCC::TipsMenu::Get();
  auto [buffers, bufferId, catStrAddr] = Vm::ScriptGetTextTableStrAddress(
      tipsMenu.TipsStringTable, tipsMenu.CategoryStringIndex);
  uint8_t* categoryString = &buffers[bufferId][catStrAddr];
  ItemsList.Clear();
  CurrentlyFocusedElement = nullptr;
  std::ranges::fill(FocusStart, nullptr);
  Group* allTipsGroup = new Group(this);
  allTipsGroup->Bounds = tipsMenu.TipsListBounds;
  allTipsGroup->RenderingBounds = tipsMenu.TipsListRenderBounds;
  ItemsList.Add(allTipsGroup);
  TipsEntryScrollPos = 0;

  // Sorting tip records
  auto& records = *TipsSystem::GetTipRecords();
  const auto recordCount = TipsSystem::GetTipCount();
  const auto indexes = [recordCount] {
    std::vector<int> result(recordCount);
    std::iota(result.begin(), result.end(), 0);
    std::ranges::sort(result,
                      TipsSystem::TipsComparator(
                          Profile::CHLCC::TipsMenu::Get().TipsStringTable,
                          Profile::CHLCC::TipsMenu::Get().SortStringIndex, 2));
    return result;
  }();
  const auto sortedView = std::ranges::views::transform(
      indexes, [&records](size_t i) -> TipsSystem::TipsDataRecord& {
        return records[i];
      });
  std::vector<int> sortedIndicesMap(recordCount);
  for (int i = 0; i < std::ssize(sortedView); i++) {
    sortedIndicesMap[sortedView[i].Id] = i;
  }

  const auto createCategory = [&](auto labelText, float yPos) {
    Label* categoryLabel = new Label();
    categoryLabel->SetText(
        labelText,
        {Profile::CHLCC::TipsMenu::Get().TipListEntryBounds.X + 5.0f, yPos},
        Profile::CHLCC::TipsMenu::Get().TipListEntryFontSize,
        RendererOutlineMode::BottomRight, 0);
    categoryLabel->Bounds.X -= 5.0f;
    categoryLabel->Bounds.Width += 5.0f;
    return categoryLabel;
  };

  const auto addTipEntryBtn = [&sortedIndicesMap, &onClick](
                                  Widgets::Group* const tipsGroup,
                                  const float currentY,
                                  TipsSystem::TipsDataRecord& record) {
    RectF bounds = Profile::CHLCC::TipsMenu::Get().TipListEntryBounds;
    bounds.Y = currentY;
    TipsEntryButton* button = new TipsEntryButton(
        sortedIndicesMap[record.Id], &record, bounds,
        Profile::CHLCC::TipsMenu::Get().TipsEntryHighlightBar);
    button->OnClickHandler = onClick;

    tipsGroup->Add(button, FDIR_DOWN);
  };

  {
    float currentY = tipsMenu.TipListEntryBounds.Y;
    for (auto& record : sortedView) {
      //  Each category is a character from the sort string and contains all
      //  tips the names of which begin with that character

      // Start new category
      // We take a character from the sort string and use that as the
      // category name inside a predefined template
      if (record.CategoryLetterIndex != currentCategoryId) {
        currentCategoryId = record.CategoryLetterIndex;

        if (currentCategoryId != std::numeric_limits<uint16_t>::max()) {
          CategoryStringBuffer[1] = UnalignedRead<uint16_t>(
              &categoryString[currentCategoryId * sizeof(uint16_t)]);
        } else {
          CategoryStringBuffer[1] = tipsMenu.CategoryString[1];
        }
        Vm::Sc3Stream categoryStrStream(
            reinterpret_cast<uint8_t*>(CategoryStringBuffer.data()));
        allTipsGroup->Add(createCategory(categoryStrStream, currentY));
        currentY += tipsMenu.TipListYPadding;
      }

      // Actual tip entry button
      addTipEntryBtn(allTipsGroup, currentY, record);
      currentY += tipsMenu.TipListYPadding;
    }
  }

  const auto createFilteredTipsGroup = [this, &createCategory, &addTipEntryBtn](
                                           auto&& tipsView,
                                           uint32_t labelStrIdx) {
    const auto& tipsMenu = Profile::CHLCC::TipsMenu::Get();
    float currentY = tipsMenu.TipListEntryBounds.Y;
    auto* tipsGroup = new Group(this);
    tipsGroup->Add(createCategory(
        Vm::ScriptGetTextTableStrAddress(tipsMenu.TipsStringTable, labelStrIdx),
        currentY));
    currentY += tipsMenu.TipListYPadding;

    size_t tipsCount = 0;
    for (auto& record : tipsView) {
      addTipEntryBtn(tipsGroup, currentY, record);
      currentY += tipsMenu.TipListYPadding;
      tipsCount++;
    }
    if (tipsCount > 0) {
      ItemsList.Add(tipsGroup);
      tipsGroup->Bounds = tipsMenu.TipsListBounds;
      tipsGroup->RenderingBounds = tipsMenu.TipsListRenderBounds;
    } else {
      delete tipsGroup;
      tipsGroup = nullptr;
    }
    return tipsCount;
  };

  const auto newRecordsView =
      std::ranges::views::transform(
          TipsSystem::GetNewTipsIndices(),
          [&records](size_t i) -> TipsSystem::TipsDataRecord& {
            return records[i];
          }) |
      std::views::reverse;
  hasNewTips =
      createFilteredTipsGroup(newRecordsView, tipsMenu.NewLabelStrIndex) != 0;

  auto unreadRecordsView =
      sortedView | std::views::filter([](auto const& record) {
        return record.IsUnread && !record.IsLocked;
      });
  createFilteredTipsGroup(unreadRecordsView, tipsMenu.UnreadLabelStrIndex);
  if (!GetFlag(SF_TITLEMODE) && hasNewTips) {
    ItemsList.Next();
  }

  TipsEntriesScrollbar = Scrollbar(
      0,
      {tipsMenu.TipsListBounds.X + tipsMenu.TipsListBounds.Width,
       tipsMenu.TipsListBounds.Y},
      0.0f, GetEndScroll(static_cast<Group*>(*ItemsList.GetCurrent())),
      &TipsEntryScrollPos, SBDIR_VERTICAL, tipsMenu.TipsScrollTrack,
      tipsMenu.TipsScrollThumb, {0.0f, 0.0f},
      tipsMenu.TipsScrollThumb.ScaledHeight(), tipsMenu.TipsListBounds);
  TipsEntriesScrollbar->SetScrollAreaBounds(tipsMenu.TipsListBounds);
  TipsEntriesScrollbar->Step = tipsMenu.TipListYPadding;

  // Number label
  NumberText->SetText(
      Vm::ScriptGetTextTableStrAddress(tipsMenu.TipsStringTable,
                                       tipsMenu.NumberLabelStrIndex),
      tipsMenu.NumberLabelPosition, tipsMenu.NumberLabelFontSize,
      RendererOutlineMode::BottomRight, tipsMenu.DefaultColorIndex);
}

void TipsMenu::UpdatePageInput(float dt) {
  using namespace Vm::Interface;
  if (!IsFocused) return;
  auto prevEntry = CurrentlyFocusedElement;
  const float oldScrollPos = TipsEntryScrollPos;

  auto checkScrollBounds = [&]() {
    return !Profile::CHLCC::TipsMenu::Get().TipsListBounds.Contains(
        CurrentlyFocusedElement->Bounds);
  };

  UI::TipsMenu::UpdateInput(dt);

  auto* curPage = static_cast<Group*>(*ItemsList.GetCurrent());

  if (CurrentlyFocusedElement != prevEntry && checkScrollBounds()) {
    if (CurrentlyFocusedElement == curPage->GetFirstFocusableChild()) {
      TipsEntryScrollPos = 0;
    } else if (CurrentlyFocusedElement == curPage->Children.back()) {
      TipsEntryScrollPos = TipsEntriesScrollbar->EndValue;
    } else {
      TipsEntryScrollPos +=
          CurrentlyFocusedElement->Bounds.Y - prevEntry->Bounds.Y;
    }
  }

  if (TipsEntriesScrollbar) {
    TipsEntriesScrollbar->UpdateInput(dt);
  }

  if (oldScrollPos != TipsEntryScrollPos) {
    float delta = oldScrollPos - TipsEntryScrollPos;
    const auto& tipsMenu = Profile::CHLCC::TipsMenu::Get();
    if (std::fmod(std::abs(delta), tipsMenu.TipListYPadding) >
        std::numeric_limits<float>::epsilon()) {
      const float newDelta = std::round(delta / tipsMenu.TipListYPadding) *
                             tipsMenu.TipListYPadding;
      TipsEntryScrollPos = oldScrollPos - newDelta;
      delta = newDelta;
    }
    curPage->Move({0, delta});

    if (TipsEntriesScrollbar && TipsEntriesScrollbar->IsScrollHeld() &&
        CurrentlyFocusedElement) {
      // advance focus during drag
      FocusDirection dir = (delta < 0) ? FDIR_DOWN : FDIR_UP;
      Widget* startElement = CurrentlyFocusedElement;
      while (
          !tipsMenu.TipsListBounds.Contains(CurrentlyFocusedElement->Bounds)) {
        AdvanceFocus(dir);
        if (CurrentlyFocusedElement == startElement) break;
      }
    }
  }

  if (!TipsEntriesScrollbar || !TipsEntriesScrollbar->IsScrollHeld())
    curPage->UpdateInput(dt);
}

void TipsMenu::DrawTipsTree() {
  const glm::vec2 animationOffset = MenuTransition.GetPageOffset();
  const auto& tipsMenu = Profile::CHLCC::TipsMenu::Get();
  glm::vec2 currentTipBackgroundPosition(
      tipsMenu.CurrentTipBackgroundPosition.x,
      tipsMenu.CurrentTipBackgroundPosition.y + animationOffset.y);
  Renderer->DrawSprite(tipsMenu.CurrentTipBackgroundSprite,
                       currentTipBackgroundPosition);
  glm::vec2 gradientPosition(tipsMenu.GradientPosition.x,
                             tipsMenu.GradientPosition.y + animationOffset.y);
  Renderer->DrawSprite(tipsMenu.TipsGradient, gradientPosition);
  const float gradientEndY = tipsMenu.TipsListBounds.Y +
                             tipsMenu.TipsListBounds.Height +
                             animationOffset.y - 5.0f;
  Renderer->DrawQuad(RectF(tipsMenu.GradientPosition.x, gradientEndY,
                           tipsMenu.TipsGradient.Bounds.Width, 91.0f),
                     RgbIntToFloat(tipsMenu.EndOfGradientColor));
  glm::vec2 treePosition(tipsMenu.TreePosition.x,
                         tipsMenu.TreePosition.y + animationOffset.y);
  Renderer->DrawSprite(tipsMenu.TipsTree, treePosition);

  const auto* const currentPage =
      static_cast<Widgets::Group*>(*ItemsList.GetCurrent());
  size_t i = 0;
  for (const auto* const widget : currentPage->Children) {
    const glm::vec2 pos = widget->Bounds.GetPos();
    const glm::vec2 linePos = pos + glm::vec2{-22, 0};
    const float bottomEdge = animationOffset.y + tipsMenu.TipsListBounds.Y +
                             tipsMenu.TipsListBounds.Height;
    const bool lastViewable =
        bottomEdge - pos.y < tipsMenu.TipListYPadding + 1.0f &&
        bottomEdge - pos.y > 0.0f;

    std::reference_wrapper<const Sprite> barSprite = tipsMenu.TipsListBgBar;
    std::reference_wrapper<const Sprite> lineSprite = tipsMenu.TipsLeftLine;
    if (const auto* const btn = dynamic_cast<const TipsEntryButton*>(widget)) {
      barSprite = tipsMenu.TipsListBgBarHole;
      lineSprite = tipsMenu.TipsLeftLineHole;
      if (btn == currentPage->Children.back()) {
        lineSprite = tipsMenu.TipsLeftLineHoleEnd;
      }
    }

    Renderer->EnableScissor();
    Renderer->SetScissorRect(currentPage->RenderingBounds);
    Renderer->DrawSprite(barSprite, pos);
    Renderer->DrawSprite(lineSprite, linePos);
    Renderer->DisableScissor();
    if (lastViewable && widget != currentPage->Children.back())
      Renderer->DrawSprite(tipsMenu.TipsLeftLineEnd,
                           linePos + glm::vec2{0, tipsMenu.TipListYPadding});
    ++i;
  }
  // Fill in the rest of the bg if tips is less than full page
  if (i * tipsMenu.TipListYPadding < tipsMenu.TipsListBounds.Height) {
    const float remainder =
        tipsMenu.TipsListBounds.Height - (i * tipsMenu.TipListYPadding);
    const float start = tipsMenu.TipsListBounds.Y + animationOffset.y +
                        (i * tipsMenu.TipListYPadding);
    RectF dest{
        tipsMenu.GradientPosition.x + animationOffset.x,
        start,
        tipsMenu.TipsListBounds.Width,
        remainder,
    };
    Renderer->DrawQuad(dest, RgbIntToFloat(tipsMenu.EndOfGradientColor));
  }
}

void TipsMenu::SwitchToTipId(int id) {
  CurrentlyDisplayedTipId = id;
  CurrentTipPage = 1;
  TipsSystem::SetTipUnreadState(id, false);
  TipsSystem::SetTipNewState(id, false);
  auto [buffers, tipsScriptBufferId] = TipsSystem::GetTipsScriptBufferCtx();

  auto tipRecord = TipsSystem::GetTipRecord(id);
  auto nameStr = TipsSystem::GetTextStringStream(id, 0);
  auto pronunciationStr = TipsSystem::GetTextStringStream(id, 1);
  const auto& tipsMenu = Profile::CHLCC::TipsMenu::Get();
  Name->SetText(nameStr, {0.0f, 0.0f}, tipsMenu.NameFontSize,
                RendererOutlineMode::BottomRight, tipsMenu.DefaultColorIndex);
  Pronunciation->SetText(
      pronunciationStr, {0.0f, 0.0f}, tipsMenu.PronunciationFontSize,
      RendererOutlineMode::BottomRight, tipsMenu.DefaultColorIndex);
  // Right alignment
  Name->MoveTo(tipsMenu.NameInitialBounds.GetPos() -
               glm::vec2{Name->Bounds.Width, 0.0f});
  Pronunciation->MoveTo(tipsMenu.PronunciationInitialBounds.GetPos() -
                        glm::vec2{Pronunciation->Bounds.Width, 0.0f});

  const int sortedTipId =
      static_cast<TipsEntryButton*>(CurrentlyFocusedElement)->Id;
  const glm::vec2 numberPosition =
      NumberText->Bounds.GetPos() + glm::vec2{NumberText->Bounds.Width, 0.0f};
  Number->SetText(fmt::format("{:4d}", sortedTipId + 1), numberPosition,
                  tipsMenu.NumberFontSize, RendererOutlineMode::BottomRight,
                  tipsMenu.DefaultColorIndex);

  CurrentPage->SetSprite(tipsMenu.CurrentPageSprites[CurrentTipPage]);
  TotalPages->SetSprite(
      tipsMenu.TotalPageSprites[tipRecord->NumberOfContentStrings]);

  TextPage.Clear();
  Vm::Sc3VmThread dummy;
  dummy.ScriptBufferId = tipsScriptBufferId;
  dummy.UseMSBBuffers = Profile::Vm::UseMsbStrings;
  dummy.IpOffset = tipRecord->StringAdr[3];
  TextPage.AddString(&dummy);
}

void TipsMenu::AdvanceTipPage(TipAdvanceMode mode) {
  auto currentRecord = TipsSystem::GetTipRecord(CurrentlyDisplayedTipId);
  const int numberOfContentStrings =
      static_cast<int>(currentRecord->NumberOfContentStrings);
  if (numberOfContentStrings == 1) return;
  CurrentTipPage += mode == TipAdvanceMode::PrevClamped ? -1 : 1;
  switch (mode) {
    case TipAdvanceMode::PrevClamped: {
      CurrentTipPage = std::max(CurrentTipPage, 1);
      break;
    }
    case TipAdvanceMode::NextClamped: {
      CurrentTipPage = std::min(CurrentTipPage, numberOfContentStrings);
      break;
    }
    case TipAdvanceMode::NextLooped: {
      if (CurrentTipPage > numberOfContentStrings) CurrentTipPage = 1;
      break;
    }
  }

  TextPage.Clear();
  auto [buffers, tipsScriptBufferId] = TipsSystem::GetTipsScriptBufferCtx();
  Vm::Sc3VmThread dummy;
  dummy.ScriptBufferId = tipsScriptBufferId;
  dummy.UseMSBBuffers = Profile::Vm::UseMsbStrings;
  dummy.IpOffset = currentRecord->StringAdr[3 + CurrentTipPage - 1];
  TextPage.AddString(&dummy);
  CurrentPage->SetSprite(
      Profile::CHLCC::TipsMenu::Get().CurrentPageSprites[CurrentTipPage]);
}

}  // namespace CHLCC
}  // namespace UI
}  // namespace Impacto