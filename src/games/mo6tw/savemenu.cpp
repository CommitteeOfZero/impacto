#include "savemenu.h"

#include "../../profile/ui/savemenu.h"
#include "../../profile/games/mo6tw/savemenu.h"
#include "../../renderer/renderer.h"
#include "../../mem.h"
#include "../../profile/scriptvars.h"
#include "../../inputsystem.h"
#include "../../ui/widgets/button.h"
#include "../../ui/widgets/mo6tw/saveentrybutton.h"
#include "../../data/savesystem.h"
#include "../../vm/vm.h"

namespace Impacto {
namespace UI {
namespace MO6TW {

using namespace Impacto::Profile::ScriptVars;

using namespace Impacto::UI::Widgets::MO6TW;

Widget* EntryGrid[Profile::MO6TW::SaveMenu::RowsPerPage]
                 [Profile::MO6TW::SaveMenu::EntriesPerRow];

void SaveMenu::MenuButtonOnClick(Widgets::Button* target) {
  target->Hovered = false;
  const SaveSystem::SaveType saveType =
      *ActiveMenuType == SaveMenuPageType::QuickLoad
          ? SaveSystem::SaveType::Quick
          : SaveSystem::SaveType::Full;

  if ((SaveSystem::GetSaveStatus(saveType, target->Id) != 0) ||
      *ActiveMenuType == SaveMenuPageType::Save) {
    ScrWork[SW_SAVEFILENO] = target->Id;
    ScrWork[SW_SAVEFILESTATUS] =
        SaveSystem::GetSaveStatus(saveType, ScrWork[SW_SAVEFILENO]);
    ChoiceMade = true;
  }
}

SaveMenu::SaveMenu() : UI::SaveMenu() {
  FadeAnimation.Direction = AnimationDirection::In;
  FadeAnimation.LoopMode = AnimationLoopMode::Stop;
  FadeAnimation.DurationIn = Profile::SaveMenu::Get().FadeInDuration;
  FadeAnimation.DurationOut = Profile::SaveMenu::Get().FadeOutDuration;
}

void SaveMenu::Show() {
  if (State != Shown) {
    MainItems = new Widgets::Group(this);
    MainItems->WrapFocus = false;

    auto onClick = [this](auto* btn) { return MenuButtonOnClick(btn); };

    Sprite entrySprite;
    Sprite entryHSprite;
    Sprite nullSprite = Sprite();
    nullSprite.Bounds = RectF(0.0f, 0.0f, 0.0f, 0.0f);

    const auto& saveMenu = Profile::MO6TW::SaveMenu::Get();
    switch (*ActiveMenuType) {
      case SaveMenuPageType::QuickLoad:
        entrySprite = saveMenu.QuickLoadEntrySprite;
        entryHSprite = saveMenu.QuickLoadEntryHighlightedSprite;
        break;
      case SaveMenuPageType::Save:
        entrySprite = saveMenu.SaveEntrySprite;
        entryHSprite = saveMenu.SaveEntryHighlightedSprite;
        break;
      case SaveMenuPageType::Load:
        entrySprite = saveMenu.LoadEntrySprite;
        entryHSprite = saveMenu.LoadEntryHighlightedSprite;
        break;
    }
    int id = 0;
    for (int i = 0; i < Profile::MO6TW::SaveMenu::RowsPerPage; i++) {
      for (int j = 0; j < Profile::MO6TW::SaveMenu::EntriesPerRow; j++) {
        SaveEntryButton* saveEntryButton = new SaveEntryButton(
            id, entrySprite, entryHSprite, nullSprite,
            glm::vec2(saveMenu.EntryStartX + (j * saveMenu.EntryXPadding),
                      saveMenu.EntryStartY + (i * saveMenu.EntryYPadding)));

        saveEntryButton->OnClickHandler = onClick;
        saveEntryButton->DisabledSprite = entrySprite;
        if (SaveSystem::GetSaveStatus(SaveSystem::SaveType::Full, id) != 0) {
          saveEntryButton->EntryActive = true;
          saveEntryButton->AddSceneTitleText(
              Vm::ScriptGetTextTableStrAddress(
                  1, SaveSystem::GetSaveTitle(SaveSystem::SaveType::Full, id)),
              20, true);
          saveEntryButton->AddPlayTimeHintText(
              Vm::ScriptGetTextTableStrAddress(0, 2), 16, true);
          saveEntryButton->AddPlayTimeText(
              Vm::ScriptGetTextTableStrAddress(0, 15), 16, true);
          saveEntryButton->AddSaveDateHintText(
              Vm::ScriptGetTextTableStrAddress(0, 3), 16, true);
          saveEntryButton->AddSaveDateText(
              Vm::ScriptGetTextTableStrAddress(0, 14), 16, true);
        } else {
          saveEntryButton->AddSceneTitleText(
              Vm::ScriptGetTextTableStrAddress(0, 1), 24, true);
        }
        saveEntryButton->Thumbnail =
            Profile::SaveMenu::Get().EmptyThumbnailSprite;
        id++;
        if (j == Profile::MO6TW::SaveMenu::EntriesPerRow - 1) {
          MainItems->Add(saveEntryButton, FDIR_RIGHT);
        } else {
          MainItems->Add(saveEntryButton);
        }
        EntryGrid[i][j] = saveEntryButton;
      }
    }
    for (int j = 0; j < Profile::MO6TW::SaveMenu::EntriesPerRow; j++) {
      for (int i = 0; i < Profile::MO6TW::SaveMenu::RowsPerPage; i++) {
        if (i != Profile::MO6TW::SaveMenu::RowsPerPage - 1) {
          EntryGrid[i][j]->SetFocus(EntryGrid[i + 1][j], FDIR_DOWN);
          EntryGrid[i + 1][j]->SetFocus(EntryGrid[i][j], FDIR_UP);
        }
      }
    }

    State = Showing;
    FadeAnimation.StartIn();
    MainItems->Show();
    CurrentlyFocusedElement = EntryGrid[0][0];
    EntryGrid[0][0]->HasFocus = true;
    if (UI::FocusedMenu != 0) {
      LastFocusedMenu = UI::FocusedMenu;
      LastFocusedMenu->IsFocused = false;
    }
    IsFocused = true;
    UI::FocusedMenu = this;
  }
}
void SaveMenu::Hide() {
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

void SaveMenu::Update(float dt) {
  UpdateInput(dt);

  FadeAnimation.Update(dt);
  if (ScrWork[SW_FILEALPHA] < 256 && State == Shown) {
    Hide();
  } else if (ScrWork[SW_FILEALPHA] == 256 && State == Hidden) {
    Show();
  }

  if (ScrWork[SW_FILEALPHA] == 256 && FadeAnimation.IsIn())
    State = Shown;
  else if (ScrWork[SW_FILEALPHA] == 0 && FadeAnimation.IsOut())
    State = Hidden;

  if (State == Shown && IsFocused) {
    MainItems->Update(dt);
    MainItems->UpdateInput(dt);
  }
}

void SaveMenu::Render() {
  if (State != Hidden && ActiveMenuType) {
    glm::vec4 col(1.0f, 1.0f, 1.0f, FadeAnimation.Progress);
    const auto& saveMenu = Profile::MO6TW::SaveMenu::Get();
    Renderer->DrawSprite(saveMenu.SaveMenuBackgroundSprite, glm::vec2(0.0f),
                         col);
    switch (*ActiveMenuType) {
      case SaveMenuPageType::QuickLoad:
        Renderer->DrawSprite(saveMenu.QuickLoadTextSprite,
                             saveMenu.MenuTitleTextPos, col);
        break;
      case SaveMenuPageType::Save:
        Renderer->DrawSprite(saveMenu.SaveTextSprite, saveMenu.MenuTitleTextPos,
                             col);
        break;
      case SaveMenuPageType::Load:
        Renderer->DrawSprite(saveMenu.LoadTextSprite, saveMenu.MenuTitleTextPos,
                             col);
        break;
    }
    MainItems->Tint = col;
    MainItems->Render();
  }
}

}  // namespace MO6TW
}  // namespace UI
}  // namespace Impacto