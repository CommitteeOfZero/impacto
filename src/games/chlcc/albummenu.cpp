#include "albummenu.h"

#include "../../profile/games/chlcc/albummenu.h"
#include "../../profile/scriptvars.h"
#include "../../profile/profile_internal.h"
#include "../../renderer/renderer.h"
#include "../../ui/ui.h"
#include "../../inputsystem.h"
#include "../../data/savesystem.h"
#include "../../ui/widgets/chlcc/albumthumbnailbutton.h"
#include "../../profile/games/chlcc/commonmenu.h"
#include "../../vm/interface/input.h"

#include "../../ui/widgets/group.h"

namespace Impacto {
namespace UI {
namespace CHLCC {
using namespace Impacto::Profile::CHLCC::CommonMenu;

using namespace Impacto::Profile::ScriptVars;

using namespace Impacto::UI::Widgets;

using namespace Impacto::Vm::Interface;
using namespace Impacto::UI::Widgets::CHLCC;

void AlbumMenu::OnCgVariationEnd(Widgets::CgViewer* target) {
  CgViewerWidget->Hide();
  ButtonGuideFade.StartIn();
}

void AlbumMenu::CgOnClick(Widgets::Button* target) {
  if (!target->IsLocked) {
    int total, viewed = 0;
    SaveSystem::GetEVStatus(target->Id, &total, &viewed);

    ShowCgViewer = true;
    CgViewerWidget->LoadCgSprites((size_t)target->Id, "bg",
                                  Profile::SaveSystem::AlbumData[target->Id]);
    ButtonGuideFade.StartOut();
  }
}

AlbumMenu::AlbumMenu() : CommonMenu(false) {
  CurrentPage = 0;
  MaxReachablePage = 0;

  RedBarSprite = InitialRedBarSprite;
  RedBarPosition = InitialRedBarPosition;

  const auto& albumMenu = Profile::CHLCC::AlbumMenu::Get();
  ButtonGuideFade.SetDuration(albumMenu.CgFadeDuration);
  ButtonGuideFade.Finish();

  CgViewerWidget = new Widgets::CgViewer(albumMenu.CgFadeDuration);
  CgViewerWidget->OnVariationEndHandler = [this](auto* btn) {
    return OnCgVariationEnd(btn);
  };
  CgViewerGroup = new Group(this);
  CgViewerGroup->Add(CgViewerWidget, FDIR_DOWN);

  auto cgOnClick = [this](auto* btn) { return CgOnClick(btn); };

  for (int k = 0; k <= albumMenu.AlbumPages; k++) {
    auto page = new Group(this);
    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 3; j++) {
        auto button = new AlbumThumbnailButton(
            (albumMenu.EntriesPerPage * k + 3 * i + j),
            (albumMenu
                 .AlbumThumbnails[albumMenu.EntriesPerPage * k + 3 * i + j]),
            albumMenu.ThumbnailHighlight, albumMenu.ThumbnailHighlight,
            glm::vec2(albumMenu.ThumbnailTemplatePosition.x +
                          albumMenu.ThumbnailOffset.x * j,
                      albumMenu.ThumbnailTemplatePosition.y +
                          albumMenu.ThumbnailOffset.y * i),
            0, 0, albumMenu.VariationUnlocked, albumMenu.VariationLocked,
            albumMenu.VariationTemplateOffset, albumMenu.LockedCG,
            albumMenu.SelectionMarkerSprite,
            albumMenu.SelectionMarkerRelativePos);
        button->OnClickHandler = cgOnClick;
        page->Add(button);
      }
    }
    Pages.push_back(page);
  }
}

void AlbumMenu::Init() {
  if (!GetFlag(SF_CONGRATULATED)) {
    return;
  }

  const auto start = Profile::CHLCC::AlbumMenu::Get().AlbumPages *
                     Profile::CHLCC::AlbumMenu::Get().EntriesPerPage;
  for (int i = start;
       i < start + Profile::CHLCC::AlbumMenu::Get().EntriesPerPage; i++) {
    SaveSystem::SetEVStatus(i);
  }
}

void AlbumMenu::Show() {
  if (State != Shown) {
    if (State != Showing) {
      ShowButtonPrompt = true;
      MenuTransition.StartIn();
      SelectAnimation.StartIn(true);
    };
    UpdatePages();
    Pages[CurrentPage]->Show();
    Pages[CurrentPage]->HasFocus = false;
    State = Showing;
    if (UI::FocusedMenu != 0) {
      LastFocusedMenu = UI::FocusedMenu;
      LastFocusedMenu->IsFocused = false;
    }
    IsFocused = true;
    UI::FocusedMenu = this;
    Pages[CurrentPage]->Children.front()->HasFocus = true;
    CurrentlyFocusedElement = Pages[CurrentPage]->Children.front();
  }
}

void AlbumMenu::Hide() {
  if (State != Hidden) {
    if (State != Hiding) {
      AlbumThumbnailButton::FocusedAlphaFadeReset();
      MenuTransition.StartOut();
    }
    Pages[CurrentPage]->HasFocus = false;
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

void AlbumMenu::Render() {
  if (State == Hidden) return;
  const auto& albumMenu = Profile::CHLCC::AlbumMenu::Get();
  CommonMenu::DrawSubmenu(albumMenu.BackgroundColor, albumMenu.CircleSprite,
                          albumMenu.AlbumMenuTitle,
                          albumMenu.AlbumMenuTitleAngle, true);

  if (MenuTransition.Progress < 0.22f) return;

  DrawPage();
  // show only when CGViewer is hidden, hiding, showing
  if (!CgViewerWidget->IsShown()) {
    CommonMenu::DrawButtonPrompt(albumMenu.ButtonGuide,
                                 albumMenu.ButtonGuidePos);
  }
  CgViewerGroup->Render();

  if (!ShowButtonPrompt) return;
  if (CgViewerWidget->IsFadingBetweenVariations() &&
      CgViewerWidget->IsOnLastVariation()) {
    float progress = CgViewerWidget->GetVariationFadeProgress();
    float alpha = glm::smoothstep(1.0f, 0.0f, progress);

    UI::DrawButtonPrompt(albumMenu.CgViewerButtonGuideVariation,
                         albumMenu.CgViewerButtonGuidePos,
                         glm::vec4(1.0f, 1.0f, 1.0f, alpha));
    UI::DrawButtonPrompt(albumMenu.CgViewerButtonGuideNoVariation,
                         albumMenu.CgViewerButtonGuideNoVariationPos,
                         glm::vec4(1.0f, 1.0f, 1.0f, 1.0f - alpha));
  } else {
    float alpha = glm::smoothstep(0.0f, 1.0f, 1.0f - ButtonGuideFade.Progress);
    const bool isOnLastVariation = CgViewerWidget->IsOnLastVariation();
    const ButtonPrompt& prompt = isOnLastVariation
                                     ? albumMenu.CgViewerButtonGuideNoVariation
                                     : albumMenu.CgViewerButtonGuideVariation;
    const glm::vec2& position =
        isOnLastVariation ? albumMenu.CgViewerButtonGuideNoVariationPos
                          : albumMenu.CgViewerButtonGuidePos;
    UI::DrawButtonPrompt(prompt, position, glm::vec4(1.0f, 1.0f, 1.0f, alpha));
  }
}

void AlbumMenu::UpdateInput(float dt) {
  using namespace Vm::Interface;
  if (!ShowCgViewer) Menu::UpdateInput(dt);
  if (State == Shown) {
    CgViewerGroup->UpdateInput(dt);
    if (!ShowCgViewer) Pages[CurrentPage]->UpdateInput(dt);
    if (PADinputButtonWentDown & PAD1B || PADinputMouseWentDown & PAD1B) {
      if (CgViewerGroup->VisibilityState != Hidden) {
        CgViewerWidget->Hide();
        ButtonGuideFade.StartIn();
      } else {
        SetFlag(SF_ALBUMEND, true);
      }
    }
    if (PADinputButtonWentDown & PAD1L1) {
      ShowButtonPrompt = !ShowButtonPrompt;
    }
    const auto updatePage = [&](int nextPage) {
      PrevPage = CurrentPage;
      if (CurrentlyFocusedElement) {
        CurrentlyFocusedElement->HasFocus = false;
        CurrentlyFocusedElement->Hovered = false;
      }
      CurrentPage = nextPage;
      Pages[CurrentPage]->Show();
      Pages[CurrentPage]->Children.front()->HasFocus = true;
      CurrentlyFocusedElement = Pages[CurrentPage]->Children.front();
    };
    if (IsFocused && !ShowCgViewer) {
      const auto albumPages = Profile::CHLCC::AlbumMenu::Get().AlbumPages +
                              GetFlag(SF_CONGRATULATED);
      if (Input::MouseWheelDeltaY < 0 ||
          PADinputButtonWentDown & PADcustom[8] || Input::TouchFlickUp ||
          Input::TouchFlickLeft) {
        updatePage((CurrentPage + 1) % albumPages);
      } else if (Input::MouseWheelDeltaY > 0 ||
                 PADinputButtonWentDown & PADcustom[7] ||
                 Input::TouchFlickDown || Input::TouchFlickRight) {
        updatePage((CurrentPage - 1 + albumPages) % albumPages);
      }
    }
  }
}

void AlbumMenu::Update(float dt) {
  const int sysMenuCt = ScrWork[SW_SYSMENUCT];

  if (ShouldHide(SF_ALBUMMENU, State)) {
    Hide();
  } else if (ShouldShow(SF_ALBUMMENU, State)) {
    Show();
  }

  if (CgViewerWidget->IsHidden() && ShowCgViewer) {
    CgViewerGroup->Hide();
    ShowCgViewer = false;
  }

  if (MenuTransition.IsOut() && (sysMenuCt == 0 || GetFlag(SF_SYSTEMMENU)) &&
      State == Hiding) {
    State = Hidden;
    Pages[CurrentPage]->Hide();
  } else if (MenuTransition.IsIn() && sysMenuCt == 10000 && State == Showing) {
    State = Shown;
    Pages[CurrentPage]->HasFocus = true;
    AlbumThumbnailButton::FocusedAlphaFadeStart();
  }

  if (State != Hidden) {
    ButtonGuideFade.Update(dt);
    MenuTransition.Update(dt);
    SelectAnimation.Update(dt);
    if (MenuTransition.Direction == AnimationDirection::Out &&
        MenuTransition.Progress <= 0.72f) {
      TitleFade.StartOut();
    } else if (MenuTransition.IsIn() &&
               (TitleFade.Direction == AnimationDirection::In ||
                TitleFade.IsOut())) {
      TitleFade.StartIn();
    }
    if (State == Shown) {
      UpdateInput(dt);
    }
    TitleFade.Update(dt);
    const auto& albumMenu = Profile::CHLCC::AlbumMenu::Get();
    CommonMenu::UpdateTitles(albumMenu.AlbumMenuTitleRightPos,
                             albumMenu.AlbumMenuTitleLeftPos);

    AlbumThumbnailButton::UpdateFocusedAlphaFade(dt);

    if (ShowCgViewer) {
      if (CgViewerGroup->VisibilityState == Hidden) CgViewerGroup->Show();
      CgViewerGroup->Update(dt);
    } else {
      auto button = static_cast<AlbumThumbnailButton*>(CurrentlyFocusedElement);
      if (button != nullptr &&
          (button->Id / albumMenu.EntriesPerPage != CurrentPage)) {
        Pages[CurrentPage]->Hide();
        CurrentPage = button->Id / albumMenu.EntriesPerPage;
        Pages[CurrentPage]->Show();
        button->HasFocus = true;
        CurrentlyFocusedElement = button;
      }
      Pages[CurrentPage]->Update(dt);
    }
  }
}

void AlbumMenu::UpdatePages() {
  int totalVariations = 0;
  int viewedVariations = 0;
  int lastNonEmptyPage = 0;
  const auto& albumMenu = Profile::CHLCC::AlbumMenu::Get();
  const int32_t albumPages = albumMenu.AlbumPages + GetFlag(SF_CONGRATULATED);
  for (int i = 0; i < albumPages * albumMenu.EntriesPerPage; i++) {
    SaveSystem::GetEVStatus(i, &totalVariations, &viewedVariations);
    const size_t currentPage = i / albumMenu.EntriesPerPage;
    static_cast<AlbumThumbnailButton*>(
        Pages[currentPage]->Children[i % albumMenu.EntriesPerPage])
        ->UpdateVariations(totalVariations, viewedVariations);

    if (viewedVariations > 0) {
      lastNonEmptyPage = static_cast<int>(currentPage);
    }
  }
  MaxReachablePage = lastNonEmptyPage + 1;

  for (int i = 0; i < albumMenu.EntriesPerPage * MaxReachablePage; i++) {
    int nextChild = ((i + 1) + ((i + 1) % 3 == 0) * 6) %
                    (albumMenu.EntriesPerPage * MaxReachablePage);
    Pages[i / albumMenu.EntriesPerPage]
        ->Children[i % albumMenu.EntriesPerPage]
        ->SetFocus(Pages[nextChild / albumMenu.EntriesPerPage]
                       ->Children[nextChild % albumMenu.EntriesPerPage],
                   FDIR_RIGHT);

    nextChild = (i - 1) - (i % 3 == 0) * 6;
    nextChild = (nextChild < 0) * albumMenu.EntriesPerPage * MaxReachablePage +
                nextChild;
    Pages[i / albumMenu.EntriesPerPage]
        ->Children[i % albumMenu.EntriesPerPage]
        ->SetFocus(Pages[nextChild / albumMenu.EntriesPerPage]
                       ->Children[nextChild % albumMenu.EntriesPerPage],
                   FDIR_LEFT);

    nextChild = (i + 3) % albumMenu.EntriesPerPage +
                (i / albumMenu.EntriesPerPage) * albumMenu.EntriesPerPage;
    Pages[i / albumMenu.EntriesPerPage]
        ->Children[i % albumMenu.EntriesPerPage]
        ->SetFocus(Pages[i / albumMenu.EntriesPerPage]
                       ->Children[nextChild % albumMenu.EntriesPerPage],
                   FDIR_DOWN);

    nextChild =
        (i - 3 < albumMenu.EntriesPerPage * (i / albumMenu.EntriesPerPage)) *
            albumMenu.EntriesPerPage +
        i - 3;
    Pages[i / albumMenu.EntriesPerPage]
        ->Children[i % albumMenu.EntriesPerPage]
        ->SetFocus(Pages[i / albumMenu.EntriesPerPage]
                       ->Children[nextChild % albumMenu.EntriesPerPage],
                   FDIR_UP);
  }
}

inline void AlbumMenu::DrawPage() {
  glm::vec2 offset = MenuTransition.GetPageOffset();
  const auto& albumMenu = Profile::CHLCC::AlbumMenu::Get();
  Renderer->DrawSprite(albumMenu.PageCountLabel,
                       albumMenu.PageLabelPosition + offset);
  Renderer->DrawSprite(albumMenu.PageNums[CurrentPage + 1],
                       albumMenu.CurrentPageNumPos + offset);
  Renderer->DrawSprite(albumMenu.PageNumSeparatorSlash,
                       albumMenu.PageNumSeparatorSlashPos + offset);
  Renderer->DrawSprite(albumMenu.ReachablePageNums[MaxReachablePage],
                       albumMenu.MaxPageNumPos + offset);

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      Renderer->DrawSprite(
          albumMenu.CGBox,
          glm::vec2(albumMenu.CGBoxTemplatePosition.x +
                        albumMenu.ThumbnailOffset.x * i,
                    albumMenu.CGBoxTemplatePosition.y +
                        albumMenu.ThumbnailOffset.y * j + offset.y));
    }
  }

  Renderer->DrawSprite(albumMenu.CGList, albumMenu.CGListPosition + offset);
  Pages[CurrentPage]->MoveTo(offset);
  Pages[CurrentPage]->Render();
  SelectAnimation.Draw(albumMenu.SelectDataSprites, albumMenu.SelectDataPos,
                       offset);
}

}  // namespace CHLCC
}  // namespace UI
}  // namespace Impacto