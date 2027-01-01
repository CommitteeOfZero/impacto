#include "clearlistmenu.h"

#include "../../profile/games/chlcc/clearlistmenu.h"
#include "../../profile/scriptvars.h"
#include "../../profile/profile_internal.h"
#include "../../renderer/renderer.h"
#include "../../ui/ui.h"
#include "../../data/savesystem.h"
#include "../../data/tipssystem.h"
#include "../../profile/games/chlcc/commonmenu.h"

namespace Impacto {
namespace UI {
namespace CHLCC {

using namespace Impacto::Profile::CHLCC::CommonMenu;
using namespace Impacto::Profile::ScriptVars;
using namespace Impacto::Profile::GameSpecific;
using namespace Impacto::UI::Widgets;
using namespace Impacto::TipsSystem;
using namespace Impacto::Profile;

ClearListMenu::ClearListMenu() : CommonMenu(false) {}

void ClearListMenu::Show() {
  if (State != Shown) {
    if (State != Showing) {
      MenuTransition.StartIn();
    }
    State = Showing;
    if (UI::FocusedMenu != 0) {
      LastFocusedMenu = UI::FocusedMenu;
      LastFocusedMenu->IsFocused = false;
    }
    IsFocused = true;
    UI::FocusedMenu = this;
  }
}

void ClearListMenu::Hide() {
  if (State != Hidden) {
    if (State != Hiding) {
      MenuTransition.StartOut();
    }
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

void ClearListMenu::Render() {
  if (State == Hidden) return;
  const auto& clearListMenu = Profile::CHLCC::ClearListMenu::Get();
  CommonMenu::DrawSubmenu(
      clearListMenu.BackgroundColor, clearListMenu.CircleSprite,
      clearListMenu.MenuTitleText, clearListMenu.MenuTitleTextAngle, true);

  if (MenuTransition.Progress < 0.22f) return;
  float yOffset = MenuTransition.GetPageOffset().y;

  Renderer->DrawSprite(clearListMenu.ClearListLabel,
                       glm::vec2(clearListMenu.LabelPosition.x,
                                 clearListMenu.LabelPosition.y + yOffset));
  DrawPlayTime(yOffset);
  DrawEndingCount(yOffset);
  DrawTIPSCount(yOffset);
  DrawAlbumCompletion(yOffset);
  DrawEndingTree(yOffset);
  CommonMenu::DrawButtonPrompt(clearListMenu.ButtonPromptSprite,
                               clearListMenu.ButtonPromptPosition);
}

void ClearListMenu::Update(float dt) {
  const int sysMenuCt = ScrWork[SW_SYSMENUCT];

  if (ShouldHide(SF_CLEARLISTMENU, State)) {
    Hide();
  } else if (ShouldShow(SF_CLEARLISTMENU, State)) {
    Show();
  }

  if (MenuTransition.IsOut() && (sysMenuCt == 0 || GetFlag(SF_SYSTEMMENU)) &&
      State == Hiding) {
    State = Hidden;
  } else if (MenuTransition.IsIn() && sysMenuCt == 10000 && State == Showing) {
    State = Shown;
  }

  if (State != Hidden) {
    MenuTransition.Update(dt);
    if (MenuTransition.Direction == AnimationDirection::Out &&
        MenuTransition.Progress <= 0.72f) {
      TitleFade.StartOut();
    } else if (MenuTransition.IsIn() &&
               (TitleFade.Direction == AnimationDirection::In ||
                TitleFade.IsOut())) {
      TitleFade.StartIn();
    }
    TitleFade.Update(dt);
    UpdateTitles(
        Profile::CHLCC::ClearListMenu::Get().MenuTitleTextRightPosition,
        Profile::CHLCC::ClearListMenu::Get().MenuTitleTextLeftPosition);
  }
}

inline void ClearListMenu::DrawPlayTime(float yOffset) {
  int totalSeconds = ScrWork[SW_TOTALPLAYTIME];
  int hours = totalSeconds / 3600;
  int minutes = (totalSeconds % 3600) / 60;
  int seconds = (totalSeconds % 3600) % 60;

  if (hours > 99) {
    hours = 99;
    minutes = 59;
    seconds = 59;
  }
  int time[6] = {hours / 10,   hours % 10,   minutes / 10,
                 minutes % 10, seconds / 10, seconds % 10};

  for (int idx = 0; idx < 6; idx++) {
    if (!(idx == 0 && time[idx] == 0)) {
      glm::vec2 position(
          Profile::CHLCC::ClearListMenu::Get().TimePositions[idx].x,
          Profile::CHLCC::ClearListMenu::Get().TimePositions[idx].y + yOffset);
      Renderer->DrawSprite(
          Profile::CHLCC::ClearListMenu::Get().Digits[time[idx]], position);
    }
  }
}

inline void ClearListMenu::DrawEndingCount(float yOffset) {
  int unlockedEndingCount = 0;
  for (int i = 0; i < Profile::CHLCC::ClearListMenu::Endings; i++) {
    unlockedEndingCount += GetFlag(SF_CLR_END1 + i);
  }
  glm::vec2 position(
      Profile::CHLCC::ClearListMenu::Get().EndingCountPosition.x,
      Profile::CHLCC::ClearListMenu::Get().EndingCountPosition.y + yOffset);
  Renderer->DrawSprite(
      Profile::CHLCC::ClearListMenu::Get().Digits[unlockedEndingCount],
      position);
}

inline void ClearListMenu::DrawTIPSCount(float yOffset) {
  int unlockedTipsCount = 0;
  size_t totalTips = GetTipCount();

  for (size_t idx = 0; idx < totalTips; idx++) {
    unlockedTipsCount += GetTipLockedState(idx) ? 0 : 1;
  }

  const int hundreds = unlockedTipsCount / 100;
  const int tens = (unlockedTipsCount / 10) % 10;
  const int ones = unlockedTipsCount % 10;

  const auto& clearListMenu = Profile::CHLCC::ClearListMenu::Get();
  if (hundreds > 0) {
    Renderer->DrawSprite(
        clearListMenu.Digits[hundreds],
        glm::vec2(clearListMenu.TIPSCountPositions[0].x,
                  clearListMenu.TIPSCountPositions[0].y + yOffset));
  }
  if (hundreds > 0 || tens > 0) {
    Renderer->DrawSprite(
        clearListMenu.Digits[tens],
        glm::vec2(clearListMenu.TIPSCountPositions[1].x,
                  clearListMenu.TIPSCountPositions[1].y + yOffset));
  }
  Renderer->DrawSprite(
      clearListMenu.Digits[ones],
      glm::vec2(clearListMenu.TIPSCountPositions[2].x,
                clearListMenu.TIPSCountPositions[2].y + yOffset));
}

inline void ClearListMenu::DrawAlbumCompletion(float yOffset) {
  int totalCount = 0, unlockedCount = 0;
  SaveSystem::GetViewedEVsCount(&totalCount, &unlockedCount);
  // The 9 bonus CGs after 100% completion don't count
  totalCount -= 9;
  unlockedCount = unlockedCount <= totalCount ? unlockedCount : totalCount;
  int percentage = unlockedCount * 100 / totalCount;
  if (percentage == 0 && (unlockedCount) != 0) {
    percentage = 1;
  }
  const auto& clearListMenu = Profile::CHLCC::ClearListMenu::Get();
  if (percentage / 100 != 0) {
    Renderer->DrawSprite(
        clearListMenu.Digits[percentage / 100],
        glm::vec2(clearListMenu.AlbumPositions[0].x,
                  clearListMenu.AlbumPositions[0].y + yOffset));
    Renderer->DrawSprite(
        clearListMenu.Digits[(percentage / 10) % 10],
        glm::vec2(clearListMenu.AlbumPositions[1].x,
                  clearListMenu.AlbumPositions[1].y + yOffset));
  } else if (percentage / 10 != 0) {
    Renderer->DrawSprite(
        clearListMenu.Digits[(percentage / 10) % 10],
        glm::vec2(clearListMenu.AlbumPositions[1].x,
                  clearListMenu.AlbumPositions[1].y + yOffset));
  }
  Renderer->DrawSprite(clearListMenu.Digits[percentage % 10],
                       glm::vec2(clearListMenu.AlbumPositions[2].x,
                                 clearListMenu.AlbumPositions[2].y + yOffset));
}

inline void ClearListMenu::DrawEndingTree(float yOffset) {
  const auto& clearListMenu = Profile::CHLCC::ClearListMenu::Get();
  for (int i = 0; i < Profile::CHLCC::ClearListMenu::Endings; i++) {
    glm::vec2 boxPosition(clearListMenu.BoxPositions[i].x,
                          clearListMenu.BoxPositions[i].y + yOffset);
    glm::vec2 thumbnailPosition(
        clearListMenu.ThumbnailPositions[i].x,
        clearListMenu.ThumbnailPositions[i].y + yOffset);
    Renderer->DrawSprite(clearListMenu.EndingBox, boxPosition);
    // Flag for the 1st ending, they are contiguous
    if (GetFlag(SF_CLR_END1 + i)) {
      Renderer->DrawSprite(clearListMenu.EndingThumbnails[i],
                           thumbnailPosition);
    } else {
      Renderer->DrawSprite(clearListMenu.LockedThumbnail, thumbnailPosition);
    }
  }
  glm::vec2 listPosition(clearListMenu.ListPosition.x,
                         clearListMenu.ListPosition.y + yOffset);
  Renderer->DrawSprite(clearListMenu.EndingList, listPosition);
}

}  // namespace CHLCC
}  // namespace UI
}  // namespace Impacto
