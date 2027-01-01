#include "savemenu.h"

#include "../../profile/ui/savemenu.h"
#include "../../profile/games/cclcc/systemmenu.h"
#include "../../renderer/renderer.h"
#include "../../mem.h"
#include "../../profile/scriptvars.h"
#include "../../inputsystem.h"
#include "../../vm/interface/input.h"
#include "../../ui/widgets/button.h"
#include "../../ui/widgets/cclcc/saveentrybutton.h"
#include "../../data/savesystem.h"
#include "../../profile/game.h"
#include "../../games/cclcc/savesystem.h"
#include "../../audio/audiosystem.h"

namespace Impacto {
namespace UI {
namespace CCLCC {

using namespace Impacto::Profile::ScriptVars;
using namespace Impacto::UI::Widgets::CCLCC;

Widget* EntryGrid[Profile::CCLCC::SaveMenu::Pages]
                 [Profile::CCLCC::SaveMenu::RowsPerPage]
                 [Profile::CCLCC::SaveMenu::EntriesPerRow];

void SaveMenu::MenuButtonOnClick(Widgets::Button* target) {
  Impacto::SaveSystem::SaveType saveType =
      *ActiveMenuType == SaveMenuPageType::QuickLoad
          ? SaveSystem::SaveType::Quick
          : SaveSystem::SaveType::Full;
  int SaveStatus = SaveSystem::GetSaveStatus(saveType, target->Id);
  if (SaveStatus == 1 || *ActiveMenuType == SaveMenuPageType::Save) {
    ScrWork[SW_SAVEFILENO] = target->Id;
    ScrWork[SW_SAVEFILETYPE] = (int)saveType;
    ScrWork[SW_SAVEFILESTATUS] =
        SaveSystem::GetSaveStatus(saveType, ScrWork[SW_SAVEFILENO]);

    ChoiceMade = true;
    SetFlag(SF_SAVEPROTECTED,
            SaveSystem::GetSaveFlags(saveType, ScrWork[SW_SAVEFILENO]) &
                SaveSystem::SaveFlagsMode::WriteProtect);
  }
  if ((*ActiveMenuType == SaveMenuPageType::Load ||
       *ActiveMenuType == SaveMenuPageType::QuickLoad) &&
      SaveStatus == 0) {
    Audio::PlayInGroup(Audio::ACG_SE, "sysse", 4, false, 0);
    return;
  }
}

SaveMenu::SaveMenu() : UI::SaveMenu(), CommonMenu(FadeAnimation) {
  PageAnimation.LoopMode = AnimationLoopMode::Stop;
  PageAnimation.DurationIn = Profile::CCLCC::SaveMenu::Get().PageSwapDuration;
}

void SaveMenu::Show() {
  if (State == Shown) return;
  auto onClick = [this](auto* btn) { return MenuButtonOnClick(btn); };

  OpenedAsDirect = GetFlag(SF_SYSTEMMENUDIRECT);
  if (!ActiveMenuType.has_value()) {
    // remap 2 3 4 -> 0 1 2
    ActiveMenuType =
        magic_enum::enum_cast<SaveMenuPageType>(ScrWork[SW_SYSMENUCNO] - 2);
  }

  CommonMenu::OnShow(Profile::SaveMenu::Get().FadeInDuration,
                     Profile::SaveMenu::Get().FadeOutDuration, FadeAnimation);

  if (State != Showing) {
    HasCleared = false;
    State = Showing;
    FadeAnimation.StartIn();
    int id = 0;
    Impacto::SaveSystem::SaveType saveType =
        *ActiveMenuType == SaveMenuPageType::QuickLoad
            ? SaveSystem::SaveType::Quick
            : SaveSystem::SaveType::Full;

    for (int p = 0; p < Profile::CCLCC::SaveMenu::Pages; ++p) {
      MainItems[p] = new Widgets::Group(this);
      MainItems[p]->WrapFocus = false;
      MainItems[p]->FocusLock = false;

      for (int i = 0; i < Profile::CCLCC::SaveMenu::RowsPerPage; i++) {
        // Start on right col
        for (int j = Profile::CCLCC::SaveMenu::EntriesPerRow - 1; j >= 0; j--) {
          const auto& saveMenu = Profile::CCLCC::SaveMenu::Get();
          glm::vec2 buttonPos =
              (j == 0) ? glm::vec2{saveMenu.EntryStartXL,
                                   saveMenu.EntryStartYL +
                                       (i * saveMenu.EntryYPadding)}
                       : glm::vec2{saveMenu.EntryStartXR,
                                   saveMenu.EntryStartYR +
                                       (i * saveMenu.EntryYPadding)};
          SaveEntryButton* saveEntryButton = new SaveEntryButton(
              id, saveMenu.EntryHighlightedBoxSprite[*ActiveMenuType],
              saveMenu.EntryHighlightedTextSprite[*ActiveMenuType], p,
              buttonPos, saveMenu.SlotLockedSprite[*ActiveMenuType], saveType,
              saveMenu.NoDataSprite[*ActiveMenuType],
              saveMenu.BrokenDataSprite[*ActiveMenuType]);

          saveEntryButton->OnClickHandler = onClick;
          id++;

          EntryGrid[p][i][j] = saveEntryButton;
          MainItems[p]->Add(saveEntryButton);

          saveEntryButton->RefreshInfo();
        }
      }
    }
    for (int p = 0; p < Profile::CCLCC::SaveMenu::Pages; ++p) {
      for (int j = Profile::CCLCC::SaveMenu::EntriesPerRow - 1; j >= 0; j--) {
        for (int i = 0; i < Profile::CCLCC::SaveMenu::RowsPerPage; i++) {
          // Right to left, top to bottom, page wrap
          if (i == 0) {
            int nextPage =
                (p == 0) ? Profile::CCLCC::SaveMenu::Pages - 1 : p - 1;
            EntryGrid[p][i][j]->SetFocus(
                EntryGrid[nextPage][Profile::CCLCC::SaveMenu::RowsPerPage - 1]
                         [j],
                FDIR_UP);
            EntryGrid[nextPage][Profile::CCLCC::SaveMenu::RowsPerPage - 1][j]
                ->SetFocus(EntryGrid[p][i][j], FDIR_DOWN);
            EntryGrid[p][i][j]->SetFocus(EntryGrid[p][i + 1][j], FDIR_DOWN);
            EntryGrid[p][i + 1][j]->SetFocus(EntryGrid[p][i][j], FDIR_UP);
            if (j == 1) {
              EntryGrid[p][i][j]->SetFocus(
                  EntryGrid[nextPage][Profile::CCLCC::SaveMenu::RowsPerPage - 1]
                           [0],
                  FDIR_RIGHT);
              EntryGrid[nextPage][Profile::CCLCC::SaveMenu::RowsPerPage - 1][0]
                  ->SetFocus(EntryGrid[p][i][j], FDIR_LEFT);
              EntryGrid[p][i][j]->SetFocus(EntryGrid[p][i][j - 1], FDIR_LEFT);
              EntryGrid[p][i][j - 1]->SetFocus(EntryGrid[p][i][j], FDIR_RIGHT);
            } else {
              EntryGrid[p][i][j]->SetFocus(EntryGrid[p][i][j + 1], FDIR_RIGHT);
              EntryGrid[p][i][j + 1]->SetFocus(EntryGrid[p][i][j], FDIR_LEFT);
              EntryGrid[p][i][j]->SetFocus(EntryGrid[p][i + 1][j + 1],
                                           FDIR_LEFT);
              EntryGrid[p][i + 1][j + 1]->SetFocus(EntryGrid[p][i][j],
                                                   FDIR_RIGHT);
            }
          } else if (i == Profile::CCLCC::SaveMenu::RowsPerPage - 1) {
            int nextPage = (p + 1) % Profile::CCLCC::SaveMenu::Pages;
            EntryGrid[p][i][j]->SetFocus(EntryGrid[nextPage][0][j], FDIR_DOWN);
            EntryGrid[nextPage][0][j]->SetFocus(EntryGrid[p][i][j], FDIR_UP);
            EntryGrid[p][i][j]->SetFocus(EntryGrid[p][i - 1][j], FDIR_UP);
            EntryGrid[p][i - 1][j]->SetFocus(EntryGrid[p][i][j], FDIR_DOWN);
            if (j == 0) {
              EntryGrid[p][i][j]->SetFocus(EntryGrid[nextPage][0][1],
                                           FDIR_LEFT);
              EntryGrid[nextPage][0][1]->SetFocus(EntryGrid[p][i][j],
                                                  FDIR_RIGHT);
              EntryGrid[p][i][j]->SetFocus(EntryGrid[p][i][j + 1], FDIR_RIGHT);
              EntryGrid[p][i][j + 1]->SetFocus(EntryGrid[p][i][j], FDIR_LEFT);
            } else {
              EntryGrid[p][i][j]->SetFocus(EntryGrid[p][i][j - 1], FDIR_LEFT);
              EntryGrid[p][i][j - 1]->SetFocus(EntryGrid[p][i][j], FDIR_RIGHT);
              EntryGrid[p][i][j]->SetFocus(EntryGrid[p][i - 1][j - 1],
                                           FDIR_RIGHT);
              EntryGrid[p][i - 1][j - 1]->SetFocus(EntryGrid[p][i][j],
                                                   FDIR_LEFT);
            }
          } else {
            int nextCol = (j + 1) % Profile::CCLCC::SaveMenu::EntriesPerRow;
            int nextRow = j == 0 ? i + 1 : i;
            int prevRow = j == 1 ? i - 1 : i;
            EntryGrid[p][i][j]->SetFocus(EntryGrid[p][nextRow][nextCol],
                                         FDIR_LEFT);
            EntryGrid[p][nextRow][nextCol]->SetFocus(EntryGrid[p][i][j],
                                                     FDIR_RIGHT);
            EntryGrid[p][i][j]->SetFocus(EntryGrid[p][prevRow][nextCol],
                                         FDIR_RIGHT);
            EntryGrid[p][prevRow][nextCol]->SetFocus(EntryGrid[p][i][j],
                                                     FDIR_LEFT);
            EntryGrid[p][i][j]->SetFocus(EntryGrid[p][i + 1][j], FDIR_DOWN);
            EntryGrid[p][i + 1][j]->SetFocus(EntryGrid[p][i][j], FDIR_UP);
            EntryGrid[p][i][j]->SetFocus(EntryGrid[p][i - 1][j], FDIR_UP);
            EntryGrid[p][i - 1][j]->SetFocus(EntryGrid[p][i][j], FDIR_DOWN);
          }
        }
      }
    }
    const int newestSaveId = SaveSystem::GetNewestSaveId(saveType);
    CurrentPage = newestSaveId / Profile::CCLCC::SaveMenu::EntriesPerPage;
    PrevPage = CurrentPage;
    MainItems[CurrentPage]->Show();
    CurrentlyFocusedElement =
        MainItems[CurrentPage]
            ->Children[newestSaveId % Profile::CCLCC::SaveMenu::EntriesPerPage];
    CurrentlyFocusedElement->HasFocus = true;
    if (UI::FocusedMenu != 0) {
      LastFocusedMenu = UI::FocusedMenu;
      LastFocusedMenu->IsFocused = false;
    }
    UI::FocusedMenu = this;
  }
}
void SaveMenu::Hide() {
  if (State != Hidden) {
    State = Hiding;
    FadeAnimation.StartOut();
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
    PrevPage = CurrentPage;
    const int focusedEntry =
        static_cast<Widgets::Button*>(CurrentlyFocusedElement)->Id %
        Profile::CCLCC::SaveMenu::EntriesPerPage;
    CurrentlyFocusedElement->HasFocus = false;
    CurrentlyFocusedElement->Hovered = false;
    CurrentPage = nextPage;
    MainItems[CurrentPage]->Show();
    CurrentlyFocusedElement = MainItems[CurrentPage]->Children[focusedEntry];
    PageAnimation.StartIn();
    Audio::PlayInGroup(Audio::ACG_SE, "sysse", 1, false, 0);
  };
  if (IsFocused) {
    MainItems[CurrentPage]->UpdateInput(dt);
    if (Input::MouseWheelDeltaY < 0 || PADinputButtonWentDown & PADcustom[8] ||
        Input::TouchFlickUp) {
      updatePage((CurrentPage + 1) % Profile::CCLCC::SaveMenu::Pages);
      IsFocused = false;
    } else if (Input::MouseWheelDeltaY > 0 ||
               PADinputButtonWentDown & PADcustom[7] || Input::TouchFlickDown) {
      updatePage((CurrentPage - 1 + Profile::CCLCC::SaveMenu::Pages) %
                 Profile::CCLCC::SaveMenu::Pages);
      IsFocused = false;
    } else {
      if (PADinputButtonRepeatAccelDown &
          (PAD1DOWN | PAD1UP | PAD1RIGHT | PAD1LEFT)) {
        Audio::PlayInGroup(Audio::ACG_SE, "sysse", 1, false, 0);
      }
    }

    const bool isLoadMenu = *ActiveMenuType == SaveMenuPageType::QuickLoad ||
                            *ActiveMenuType == SaveMenuPageType::Load;
    const Impacto::SaveSystem::SaveType saveType =
        *ActiveMenuType == SaveMenuPageType::QuickLoad
            ? SaveSystem::SaveType::Quick
            : SaveSystem::SaveType::Full;

    if ((Input::CurrentInputDevice == Input::Device::Mouse ||
         Input::CurrentInputDevice == Input::Device::Touch) &&
        (PADinputMouseWentDown & PAD1A)) {
      const auto& entries = MainItems[CurrentPage]->Children;
      const auto hoveredEntry =
          std::find_if(entries.begin(), entries.end(),
                       [](const Widget* entry) { return entry->Hovered; });

      const bool noEntriesHovered = hoveredEntry == entries.end();
      bool clickedEmptyLoadSlot = false;

      if (!noEntriesHovered && isLoadMenu) {
        const auto hoveredButton = static_cast<SaveEntryButton*>(*hoveredEntry);
        clickedEmptyLoadSlot =
            SaveSystem::GetSaveStatus(saveType, hoveredButton->Id) == 0;
      }

      if (noEntriesHovered || clickedEmptyLoadSlot) {
        PADinputMouseWentDown &= ~PAD1A;
        PADinputButtonWentDown &= ~PAD1A;
      }
    }

    if (isLoadMenu && CurrentlyFocusedElement &&
        (PADinputButtonWentDown & PAD1A)) {
      auto saveButton = static_cast<SaveEntryButton*>(CurrentlyFocusedElement);
      if (SaveSystem::GetSaveStatus(saveType, saveButton->Id) == 0) {
        PADinputMouseWentDown &= ~PAD1A;
        PADinputButtonWentDown &= ~PAD1A;
      }
    }

    if (CurrentlyFocusedElement && (PADinputButtonWentDown & PAD1Y)) {
      auto saveButton = static_cast<SaveEntryButton*>(CurrentlyFocusedElement);
      if (SaveSystem::GetSaveStatus(saveType, saveButton->Id) == 1) {
        saveButton->ToggleLock();
        saveButton->RefreshInfo();
        Audio::PlayInGroup(Audio::ACG_SE, "sysse", 2, false, 0);
      } else {
        Audio::PlayInGroup(Audio::ACG_SE, "sysse", 4, false, 0);
      }
    }
  }
}

void SaveMenu::Update(float dt) {
  if (LastSubMenuCt > ScrWork[SW_SYSSUBMENUCT] &&
      ScrWork[SW_SYSSUBMENUCT] < 32 && State != Hidden && State != Hiding) {
    Hide();
  } else if (LastSubMenuCt < ScrWork[SW_SYSSUBMENUCT] &&
             ScrWork[SW_SYSSUBMENUCT] > 0 && State != Shown &&
             State != Showing &&
             (ScrWork[SW_SYSSUBMENUNO] == 0 || ScrWork[SW_SYSSUBMENUNO] == 3 ||
              ScrWork[SW_SYSSUBMENUNO] == 4)) {
    Show();
  }
  if (State != Hidden) {
    FadeAnimation.Update(dt);
    PageAnimation.Update(dt);
  }

  if (State == Shown &&
      (ScrWork[SW_SYSSUBMENUNO] == 0 || ScrWork[SW_SYSSUBMENUNO] == 3 ||
       ScrWork[SW_SYSSUBMENUNO] == 4)) {
    UpdateInput(dt);
  }

  if (State == Showing && FadeAnimation.Progress == 1.0f &&
      ScrWork[SW_SYSSUBMENUCT] == 32) {
    State = Shown;
    IsFocused = true;
  } else if (State == Hiding && FadeAnimation.Progress == 0.0f &&
             ScrWork[SW_SYSSUBMENUCT] == 0) {
    State = Hidden;
    ActiveMenuType = std::nullopt;
    IsFocused = false;
    if (UI::FocusedMenu) UI::FocusedMenu->IsFocused = true;
  }

  if (State == Shown && IsFocused && CurrentlyFocusedElement) {
    int oldPage = CurrentPage;
    MainItems[CurrentPage]->Update(dt);
    CurrentPage =
        dynamic_cast<SaveEntryButton*>(CurrentlyFocusedElement)->GetPage();
    if (CurrentPage != oldPage) {
      auto focusedElem = CurrentlyFocusedElement;
      PageAnimation.StartIn();
      MainItems[CurrentPage]->Show();
      CurrentlyFocusedElement = focusedElem;
      CurrentlyFocusedElement->HasFocus = true;
      IsFocused = false;
    }
  }
  if (State == Hidden && !HasCleared) {
    for (int p = 0; p < Profile::CCLCC::SaveMenu::Pages; ++p) {
      MainItems[p]->Clear();
      delete MainItems[p];
      MainItems[p] = nullptr;
    }
    CurrentlyFocusedElement = nullptr;
    HasCleared = true;
  }
  if (PageAnimation.IsIn()) {
    MainItems[PrevPage]->MoveTo({0, 0});
    MainItems[PrevPage]->Hide();
    PageAnimation.Progress = 0.0f;
    PrevPage = CurrentPage;
    IsFocused = true;
    if (CurrentlyFocusedElement) CurrentlyFocusedElement->HasFocus = true;
  }
  LastSubMenuCt = ScrWork[SW_SYSSUBMENUCT];
}

void SaveMenu::Render() {
  if (State == Hidden) return;

  const glm::vec4 col(1.0f, 1.0f, 1.0f,
                      glm::smoothstep(0.0f, 1.0f, FadeAnimation.Progress));
  const float transitionProgress =
      OpenedAsDirect ? 1.0f : FadeAnimation.Progress;
  const glm::vec2 transitionOffset = {
      transitionProgress * 32 * 200 * 0.0625 - 400, 0};

  if (OpenedAsDirect) CommonMenu::DrawBgSprite<false>(State, FadeAnimation);

  const auto& saveMenu = Profile::CCLCC::SaveMenu::Get();
  Renderer->DrawSprite(saveMenu.MenuTextSprite[*ActiveMenuType],
                       saveMenu.MenuTextPosition + transitionOffset, col);
  MainItems[CurrentPage]->Tint = col;
  if (PageAnimation.State == AnimationState::Playing) {
    bool isNextBelow =
        ((PrevPage + 1) % Profile::CCLCC::SaveMenu::Pages) == CurrentPage;
    const auto& game = Profile::Game::Get();
    const float currentYPos =
        (1.0f - PageAnimation.Progress) *
        (isNextBelow ? game.DesignHeight : -game.DesignHeight);
    const float prevYPos = isNextBelow ? currentYPos - game.DesignHeight
                                       : currentYPos + game.DesignHeight;
    const glm::vec2 currentOffset{0, currentYPos};
    const glm::vec2 prevOffset{0, prevYPos};

    Renderer->DrawSprite(
        saveMenu.EntrySlotsSprite[*ActiveMenuType],
        saveMenu.SlotsBackgroundPosition + transitionOffset + prevOffset, col);
    Renderer->DrawSprite(
        saveMenu.EntrySlotsSprite[*ActiveMenuType],
        saveMenu.SlotsBackgroundPosition + transitionOffset + currentOffset,
        col);
    MainItems[PrevPage]->MoveTo(transitionOffset + prevOffset);
    MainItems[CurrentPage]->MoveTo(transitionOffset + currentOffset);
    MainItems[PrevPage]->Render();
    MainItems[CurrentPage]->Render();

    const glm::vec2 prevPgNumPos =
        saveMenu.PageNumberPosition + transitionOffset + prevOffset;
    const glm::vec2 curPgNumPos =
        saveMenu.PageNumberPosition + transitionOffset + currentOffset;
    Renderer->DrawSprite(saveMenu.PageNumSprite[*ActiveMenuType][PrevPage],
                         prevPgNumPos, col);
    Renderer->DrawSprite(saveMenu.PageNumSprite[*ActiveMenuType][CurrentPage],
                         curPgNumPos, col);
  } else {
    Renderer->DrawSprite(saveMenu.EntrySlotsSprite[*ActiveMenuType],
                         saveMenu.SlotsBackgroundPosition + transitionOffset,
                         col);
    MainItems[CurrentPage]->MoveTo(transitionOffset);
    MainItems[CurrentPage]->Render();
    Renderer->DrawSprite(saveMenu.PageNumSprite[*ActiveMenuType][CurrentPage],
                         saveMenu.PageNumberPosition + transitionOffset, col);
  }

  if (ScrWork[SW_SYSSUBMENUNO] == 0 || ScrWork[SW_SYSSUBMENUNO] == 3 ||
      ScrWork[SW_SYSSUBMENUNO] == 4) {
    CommonMenu::DrawOverlay();
    if (GetFlag(SF_TITLEMODE)) {
      CommonMenu::DrawSmoke(Profile::CCLCC::SystemMenu::SmokeOpacityNormal *
                            (1.0f - FadeAnimation.Progress));
    }
  }

  UI::DrawButtonPrompt(saveMenu.ButtonGuideSprite[*ActiveMenuType],
                       saveMenu.GuidePosition, col);
}

void SaveMenu::RefreshCurrentEntryInfo() {
  if (!CurrentlyFocusedElement) return;
  static_cast<SaveEntryButton*>(CurrentlyFocusedElement)->RefreshInfo();
}

}  // namespace CCLCC
}  // namespace UI
}  // namespace Impacto