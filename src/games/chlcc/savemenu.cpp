#include "savemenu.h"

#include <algorithm>

#include "../../profile/ui/savemenu.h"
#include "../../profile/games/chlcc/savemenu.h"
#include "../../profile/games/chlcc/commonmenu.h"
#include "../../renderer/renderer.h"
#include "../../mem.h"
#include "../../profile/scriptvars.h"
#include "../../inputsystem.h"
#include "../../vm/interface/input.h"
#include "../../ui/widgets/button.h"
#include "../../ui/widgets/chlcc/saveentrybutton.h"
#include "../../data/savesystem.h"
#include "../../profile/game.h"

namespace Impacto {
namespace UI {
namespace CHLCC {

using namespace Impacto::Profile::ScriptVars;

using namespace Impacto::UI::Widgets::CHLCC;

Widget* EntryGrid[Profile::CHLCC::SaveMenu::EntriesPerPage];

void SaveMenu::MenuButtonOnClick(Widgets::Button* target) {
  if ((SaveSystem::GetSaveStatus(EntryType, target->Id) == 1) ||
      *ActiveMenuType == SaveMenuPageType::Save) {
    ScrWork[SW_SAVEFILENO] = target->Id;
    ScrWork[SW_SAVEFILESTATUS] =
        SaveSystem::GetSaveStatus(EntryType, ScrWork[SW_SAVEFILENO]);

    SetFlag(SF_SAVEPROTECTED,
            SaveSystem::GetSaveFlags(EntryType, ScrWork[SW_SAVEFILENO]) &
                SaveSystem::SaveFlagsMode::WriteProtect);
    ChoiceMade = true;
  }
}

SaveMenu::SaveMenu() : UI::SaveMenu(), CommonMenu(true) {
  auto onClick = [this](auto* btn) { return MenuButtonOnClick(btn); };

  // Quick Save Pages initialization

  const auto& saveMenu = Profile::CHLCC::SaveMenu::Get();
  for (int i = 0; i < Profile::CHLCC::SaveMenu::Pages; i++) {
    Widgets::Group* mainItems = new Widgets::Group(this);
    mainItems->WrapFocus = false;

    for (int j = 0; j < Profile::CHLCC::SaveMenu::EntriesPerPage; j++) {
      SaveEntryButton* saveEntryButton = new SaveEntryButton(
          i * Profile::CHLCC::SaveMenu::EntriesPerPage + j,
          saveMenu.QuickLoadEntrySprite, saveMenu.EntryHighlightedSprite,
          saveMenu.QuickLoadEntrySprite, saveMenu.EntryPositions[j], i, false,
          saveMenu.LockedSymbolSprite);
      saveEntryButton->OnClickHandler = onClick;
      saveEntryButton->AddThumbnail(
          Profile::SaveMenu::Get().EmptyThumbnailSprite,
          saveMenu.ThumbnailRelativePos);
      mainItems->Add(saveEntryButton);
      EntryGrid[j] = saveEntryButton;
    }

    // Yes I know this is bad...
    for (int k = 0; k < Profile::CHLCC::SaveMenu::EntriesPerPage - 2; k++) {
      if (k % 3 == 0) {
        EntryGrid[k]->SetFocus(EntryGrid[(k % 2) + 4], FDIR_RIGHT);
        EntryGrid[k + 1]->SetFocus(EntryGrid[(k % 2) + 4], FDIR_RIGHT);
        EntryGrid[(k % 2) + 4]->SetFocus(EntryGrid[k], FDIR_LEFT);
      }
      EntryGrid[k]->SetFocus(EntryGrid[(k + 1) % 4], FDIR_DOWN);
      EntryGrid[(k + 1) % 4]->SetFocus(EntryGrid[k], FDIR_UP);
    }
    EntryGrid[4]->SetFocus(EntryGrid[5], FDIR_DOWN);
    EntryGrid[4]->SetFocus(EntryGrid[5], FDIR_UP);
    EntryGrid[5]->SetFocus(EntryGrid[4], FDIR_UP);
    EntryGrid[5]->SetFocus(EntryGrid[4], FDIR_DOWN);

    QuickSavePages.push_back(mainItems);
  }
  // Maintaining focus across pages
  for (auto pageItr = QuickSavePages.begin(); pageItr != QuickSavePages.end();
       pageItr++) {
    auto prevItr = pageItr;
    auto nextItr = pageItr;
    // Page 1 leads to page 8 to the left
    if (pageItr == QuickSavePages.begin()) {
      prevItr = QuickSavePages.end();
    }
    prevItr--;
    // Page 8 leads to page 1 to the left
    if (pageItr == --QuickSavePages.end()) {
      nextItr = QuickSavePages.begin();
    } else {
      nextItr++;
    }
    Widgets::Group* curr = *pageItr;
    Widgets::Group* prev = *prevItr;
    Widgets::Group* next = *nextItr;
    for (int k = 0; k < Profile::CHLCC::SaveMenu::EntriesPerPage - 2; k++) {
      curr->Children[k]->SetFocus(prev->Children[4 + k / 2], FDIR_LEFT);
    }
    curr->Children[4]->SetFocus(next->Children[0], FDIR_RIGHT);
    curr->Children[5]->SetFocus(next->Children[3], FDIR_RIGHT);
  }

  // Full Save Pages initialization

  for (int i = 0; i < Profile::CHLCC::SaveMenu::Pages; i++) {
    Widgets::Group* mainItems = new Widgets::Group(this);
    mainItems->WrapFocus = false;

    for (int j = 0; j < Profile::CHLCC::SaveMenu::EntriesPerPage; j++) {
      SaveEntryButton* saveEntryButton = new SaveEntryButton(
          i * Profile::CHLCC::SaveMenu::EntriesPerPage + j,
          saveMenu.SaveEntrySprite, saveMenu.EntryHighlightedSprite,
          saveMenu.SaveEntrySprite, saveMenu.EntryPositions[j], i, true,
          saveMenu.LockedSymbolSprite);
      saveEntryButton->OnClickHandler = onClick;
      mainItems->Add(saveEntryButton);
      EntryGrid[j] = saveEntryButton;
    }

    // Yes I know this is bad...
    for (int k = 0; k < Profile::CHLCC::SaveMenu::EntriesPerPage - 2; k++) {
      if (k % 3 == 0) {
        EntryGrid[k]->SetFocus(EntryGrid[(k % 2) + 4], FDIR_RIGHT);
        EntryGrid[k + 1]->SetFocus(EntryGrid[(k % 2) + 4], FDIR_RIGHT);
        EntryGrid[(k % 2) + 4]->SetFocus(EntryGrid[k], FDIR_LEFT);
      }
      EntryGrid[k]->SetFocus(EntryGrid[(k + 1) % 4], FDIR_DOWN);
      EntryGrid[(k + 1) % 4]->SetFocus(EntryGrid[k], FDIR_UP);
    }
    EntryGrid[4]->SetFocus(EntryGrid[5], FDIR_DOWN);
    EntryGrid[4]->SetFocus(EntryGrid[5], FDIR_UP);
    EntryGrid[5]->SetFocus(EntryGrid[4], FDIR_UP);
    EntryGrid[5]->SetFocus(EntryGrid[4], FDIR_DOWN);

    FullSavePages.push_back(mainItems);
  }

  // Maintaining focus across pages
  for (auto pageItr = FullSavePages.begin(); pageItr != FullSavePages.end();
       pageItr++) {
    auto prevItr = pageItr;
    auto nextItr = pageItr;
    // Page 1 leads to page 8 to the left
    if (pageItr == FullSavePages.begin()) {
      prevItr = FullSavePages.end();
    }
    prevItr--;
    // Page 8 leads to page 1 to the right
    if (pageItr == --FullSavePages.end()) {
      nextItr = FullSavePages.begin();
    } else {
      nextItr++;
    }
    Widgets::Group* curr = *pageItr;
    Widgets::Group* prev = *prevItr;
    Widgets::Group* next = *nextItr;
    for (int k = 0; k < Profile::CHLCC::SaveMenu::EntriesPerPage - 2; k++) {
      curr->Children[k]->SetFocus(prev->Children[4 + k / 2], FDIR_LEFT);
    }
    curr->Children[4]->SetFocus(next->Children[0], FDIR_RIGHT);
    curr->Children[5]->SetFocus(next->Children[3], FDIR_RIGHT);
  }
}

void SaveMenu::Init() {
  SetFlag(SF_SAVEPROTECTCHANGED, 0);

  const auto& saveMenu = Profile::CHLCC::SaveMenu::Get();
  switch (*ActiveMenuType) {
    case SaveMenuPageType::QuickLoad:
      EntryType = SaveSystem::SaveType::Quick;
      SavePages = &QuickSavePages;
      BackgroundColor = saveMenu.QuickLoadBackgroundColor;
      CircleSprite = saveMenu.QuickLoadCircle;
      MenuTitleTextSprite = saveMenu.QuickLoadTextSprite;
      CurrentPage = &CurrentQuickSavePage;
      break;
    case SaveMenuPageType::Save:
      EntryType = SaveSystem::SaveType::Full;
      SavePages = &FullSavePages;
      BackgroundColor = saveMenu.SaveBackgroundColor;
      CircleSprite = saveMenu.SaveCircle;
      MenuTitleTextSprite = saveMenu.SaveTextSprite;
      CurrentPage = &CurrentFullSavePage;
      break;
    case SaveMenuPageType::Load:
      EntryType = SaveSystem::SaveType::Full;
      SavePages = &FullSavePages;
      BackgroundColor = saveMenu.LoadBackgroundColor;
      CircleSprite = saveMenu.LoadCircle;
      MenuTitleTextSprite = saveMenu.LoadTextSprite;
      CurrentPage = &CurrentFullSavePage;
      break;
  }

  for (auto mainItems : *SavePages) {
    mainItems->Bounds = RectF(0.0f, 0.0f, Profile::Game::Get().DesignWidth,
                              Profile::Game::Get().DesignHeight);
    for (auto widget : mainItems->Children) {
      static_cast<SaveEntryButton*>(widget)->RefreshInfo(EntryType);
    }
  }
}

void SaveMenu::Show() {
  if (State != Shown) {
    if (State != Showing) {
      MenuTransition.StartIn();
      FromSystemMenuTransition->StartIn();
      SelectAnimation.StartIn(true);
    }
    const int newestSaveId = SaveSystem::GetNewestSaveId(EntryType);
    *CurrentPage = newestSaveId / Profile::CHLCC::SaveMenu::EntriesPerPage;
    SavePages->at(*CurrentPage)->Show();
    SavePages->at(*CurrentPage)->HasFocus = false;
    State = Showing;
    if (UI::FocusedMenu != 0) {
      LastFocusedMenu = UI::FocusedMenu;
      LastFocusedMenu->IsFocused = false;
    }
    IsFocused = true;
    UI::FocusedMenu = this;
    CurrentlyFocusedElement =
        SavePages->at(*CurrentPage)
            ->Children[newestSaveId % Profile::CHLCC::SaveMenu::EntriesPerPage];
    CurrentlyFocusedElement->HasFocus = true;
  }
}
void SaveMenu::Hide() {
  if (State != Hidden) {
    const bool isLoading = GetFlag(SF_RESTARTMASK);
    if (isLoading) {
      State = Hidden;
      MenuTransition.Finish(AnimationDirection::Out);
      FromSystemMenuTransition->Finish(AnimationDirection::Out);
      CurrentlyFocusedElement->Hovered = false;
      CurrentlyFocusedElement->HasFocus = false;
    } else {
      if (State != Hiding) {
        SaveEntryButton::FocusedAlphaFadeReset();
        MenuTransition.StartOut();
        FromSystemMenuTransition->StartOut();
      }
      State = Hiding;
    }
    SavePages->at(*CurrentPage)->HasFocus = false;
    if (LastFocusedMenu != 0) {
      UI::FocusedMenu = LastFocusedMenu;
      LastFocusedMenu->IsFocused = true;
    } else {
      UI::FocusedMenu = 0;
    }
    IsFocused = false;
  }
}

void SaveMenu::UpdateInput(float dt) {
  using namespace Vm::Interface;
  Menu::UpdateInput(dt);
  const auto updatePage = [&](int nextPage) {
    PrevPage = *CurrentPage;
    const int focusedEntry =
        static_cast<Widgets::Button*>(CurrentlyFocusedElement)->Id %
        Profile::CHLCC::SaveMenu::EntriesPerPage;
    CurrentlyFocusedElement->HasFocus = false;
    CurrentlyFocusedElement->Hovered = false;
    *CurrentPage = nextPage;
    SavePages->at(*CurrentPage)->Show();
    CurrentlyFocusedElement =
        SavePages->at(*CurrentPage)->Children[focusedEntry];
    CurrentlyFocusedElement->HasFocus = true;
  };

  const bool isLoadMenu = *ActiveMenuType == SaveMenuPageType::Load ||
                          *ActiveMenuType == SaveMenuPageType::QuickLoad;
  if (IsFocused) {
    SavePages->at(*CurrentPage)->UpdateInput(dt);

    if ((Input::CurrentInputDevice == Input::Device::Mouse ||
         Input::CurrentInputDevice == Input::Device::Touch) &&
        (PADinputMouseWentDown & PAD1A)) {
      const auto& entries = SavePages->at(*CurrentPage)->Children;
      const auto hoveredEntry =
          std::find_if(entries.begin(), entries.end(),
                       [](const Widget* entry) { return entry->Hovered; });

      const bool noEntriesHovered = hoveredEntry == entries.end();
      bool clickedEmptyLoadSlot = false;

      if (!noEntriesHovered && isLoadMenu) {
        const auto hoveredButton = static_cast<SaveEntryButton*>(*hoveredEntry);
        clickedEmptyLoadSlot =
            SaveSystem::GetSaveStatus(EntryType, hoveredButton->Id) == 0;
      }

      if (noEntriesHovered || clickedEmptyLoadSlot) {
        PADinputMouseWentDown &= ~PAD1A;
        PADinputButtonWentDown &= ~PAD1A;
      }
    }

    const bool nextPage = Input::MouseWheelDeltaY < 0 ||
                          PADinputButtonWentDown & PADcustom[8] ||
                          Input::TouchFlickUp || Input::TouchFlickLeft;
    const bool prevPage = Input::MouseWheelDeltaY > 0 ||
                          PADinputButtonWentDown & PADcustom[7] ||
                          Input::TouchFlickDown || Input::TouchFlickRight;
    if (nextPage) {
      updatePage((*CurrentPage + 1) % Profile::CHLCC::SaveMenu::Pages);
    } else if (prevPage) {
      updatePage((*CurrentPage - 1 + Profile::CHLCC::SaveMenu::Pages) %
                 Profile::CHLCC::SaveMenu::Pages);
    }

    if (CurrentlyFocusedElement && (PADinputButtonWentDown & PAD1Y)) {
      auto saveButton = static_cast<SaveEntryButton*>(CurrentlyFocusedElement);
      if (SaveSystem::GetSaveStatus(EntryType, saveButton->Id) == 1) {
        saveButton->ToggleLock(EntryType);
        saveButton->RefreshInfo(EntryType);
        SetFlag(SF_SAVEPROTECTCHANGED, 1);
      }
    }

    if (isLoadMenu && CurrentlyFocusedElement &&
        (PADinputButtonWentDown & PAD1A)) {
      auto saveButton = static_cast<SaveEntryButton*>(CurrentlyFocusedElement);
      if (SaveSystem::GetSaveStatus(EntryType, saveButton->Id) == 0) {
        PADinputMouseWentDown &= ~PAD1A;
        PADinputButtonWentDown &= ~PAD1A;
      }
    }
  }
}

void SaveMenu::Update(float dt) {
  const int sysMenuCt = ScrWork[SW_SYSMENUCT];
  const int systemMenuCHG = ScrWork[SW_SYSTEMMENUCHG];

  if (ShouldHide(SF_SAVEMENU, State, true)) {
    Hide();
  } else if (ShouldShow(SF_SAVEMENU, State)) {
    Show();
  }

  if (MenuTransition.IsOut() && !GetFlag(SF_SAVEMENU) && systemMenuCHG == 0 &&
      (sysMenuCt == 0 || GetFlag(SF_SYSTEMMENU)) && State == Hiding) {
    State = Hidden;
    SavePages->at(*CurrentPage)->Hide();
  } else if (MenuTransition.IsIn() && sysMenuCt == 10000 &&
             (systemMenuCHG == 0 || systemMenuCHG == 64) &&
             GetFlag(SF_SAVEMENU) && State == Showing) {
    State = Shown;
    SavePages->at(*CurrentPage)->HasFocus = true;
    SaveEntryButton::FocusedAlphaFadeStart();
  }

  if (State != Hidden) {
    MenuTransition.Update(dt);
    SelectAnimation.Update(dt);
    FromSystemMenuTransition->Update(dt);
    if (MenuTransition.Direction == AnimationDirection::Out &&
        MenuTransition.Progress <= 0.72f) {
      TitleFade.StartOut();
    } else if (MenuTransition.IsIn() &&
               (TitleFade.Direction == AnimationDirection::In ||
                TitleFade.IsOut())) {
      TitleFade.StartIn();
    }
    TitleFade.Update(dt);
    const glm::vec2 rightTitlePos = {
        Profile::CHLCC::SaveMenu::Get().MenuTitleTextRightPos.x,
        Profile::CHLCC::SaveMenu::Get().MenuTitleTextRightPos.y -
            (MenuTitleTextSprite.Bounds.Height + 2.0f) / 2.0f};
    UpdateTitles(rightTitlePos,
                 Profile::CHLCC::SaveMenu::Get().MenuTitleTextLeftPos);
    if (IsFocused) {
      SavePages->at(*CurrentPage)->Update(dt);
      SaveEntryButton::UpdateFocusedAlphaFade(dt);
      auto currentlyFocusedButton =
          static_cast<SaveEntryButton*>(CurrentlyFocusedElement);
      if (currentlyFocusedButton) {
        int newPage = currentlyFocusedButton->GetPage();
        if (newPage != *CurrentPage) {
          SavePages->at(*CurrentPage)->Hide();
          *CurrentPage = newPage;
          SavePages->at(*CurrentPage)->Show();
          currentlyFocusedButton->HasFocus = true;
          CurrentlyFocusedElement = currentlyFocusedButton;
        }
      }
    } else {
      // We want to keep the fade even when the confirmation prompt appears
      SaveEntryButton::UpdateFocusedAlphaFade(dt);
    }
  }
  if (State == Shown) {
    UpdateInput(dt);
  }
}

void SaveMenu::Render() {
  if (State == Hidden) return;
  const auto& saveMenu = Profile::CHLCC::SaveMenu::Get();
  CommonMenu::DrawSubmenu(BackgroundColor, CircleSprite, MenuTitleTextSprite,
                          saveMenu.MenuTitleTextAngle, true);
  if (MenuTransition.Progress < 0.22f) return;
  glm::vec2 offset = MenuTransition.GetPageOffset();

  SavePages->at(*CurrentPage)->MoveTo(offset);
  SavePages->at(*CurrentPage)->Render();
  Renderer->DrawSprite(saveMenu.SaveListSprite,
                       saveMenu.SaveListPosition + offset);
  DrawPageNumber(offset.y);
  CommonMenu::DrawButtonPrompt(saveMenu.ButtonPromptSprite,
                               saveMenu.ButtonPromptPosition);
  SelectAnimation.Draw(saveMenu.SelectDataTextSprites,
                       saveMenu.SelectDataTextPositions, offset);
}

inline void SaveMenu::DrawPageNumber(float yOffset) {
  const auto& saveMenu = Profile::CHLCC::SaveMenu::Get();
  Renderer->DrawSprite(saveMenu.PageNumBackgroundSprite,
                       glm::vec2(saveMenu.PageNumBackgroundPos.x,
                                 saveMenu.PageNumBackgroundPos.y + yOffset));
  Renderer->DrawSprite(saveMenu.BigDigits[*CurrentPage + 1],
                       glm::vec2(saveMenu.CurrentPageNumPos.x,
                                 saveMenu.CurrentPageNumPos.y + yOffset));
  Renderer->DrawSprite(
      saveMenu.PageNumSeparatorSlashSprite,
      glm::vec2(saveMenu.PageNumSeparatorSlashPos.x,
                saveMenu.PageNumSeparatorSlashPos.y + yOffset));
  Renderer->DrawSprite(
      saveMenu.MaxPageNumSprite,
      glm::vec2(saveMenu.MaxPageNumPos.x, saveMenu.MaxPageNumPos.y + yOffset));
}

void SaveMenu::RefreshCurrentEntryInfo() {
  if (!CurrentlyFocusedElement) return;
  static_cast<SaveEntryButton*>(CurrentlyFocusedElement)
      ->RefreshInfo(EntryType);
}

}  // namespace CHLCC
}  // namespace UI
}  // namespace Impacto