#include "trophymenu.h"

#include "../../renderer/renderer.h"
#include "../../mem.h"
#include "../../vm/vm.h"
#include "../../profile/scriptvars.h"
#include "../../profile/ui/trophymenu.h"
#include "../../profile/games/chlcc/trophymenu.h"
#include "../../profile/games/chlcc/commonmenu.h"

#include "../../inputsystem.h"
#include "../../vm/interface/input.h"
#include "../../data/achievementsystem.h"
#include "../../data/achievementsystemcommon.h"
#include "../../profile/data/achievementsystem.h"
#include "../../ui/widgets/chlcc/trophymenuentry.h"

#include <array>
#include <fmt/format.h>
#include <magic_enum/magic_enum_containers.hpp>

namespace Impacto {
namespace UI {
namespace CHLCC {

using namespace Impacto::Profile::CHLCC::CommonMenu;

using namespace Impacto::Profile::TrophyMenu;
using namespace Impacto::Profile::ScriptVars;
using namespace Impacto::Profile::GameSpecific;

using namespace Impacto::Vm::Interface;

using namespace Impacto::UI::Widgets;
using namespace Impacto::UI::Widgets::CHLCC;

TrophyMenu::TrophyMenu() : CommonMenu(true) {
  TrophyCountHintLabel.Enabled = false;
  const auto& trophyMenu = Profile::CHLCC::TrophyMenu::Get();
  TrophyCountHintLabel.MoveTo(trophyMenu.TrophyCountHintLabelPos);

  BronzeCountLabel.MoveTo(trophyMenu.BronzeTrophyPos +
                          trophyMenu.RarityCountOffset);
  SilverCountLabel.MoveTo(trophyMenu.SilverTrophyPos +
                          trophyMenu.RarityCountOffset);
  GoldCountLabel.MoveTo(trophyMenu.GoldTrophyPos +
                        trophyMenu.RarityCountOffset);
  PlatinumCountLabel.MoveTo(trophyMenu.PlatinumTrophyPos +
                            trophyMenu.RarityCountOffset);
}

void TrophyMenu::UpdateRarityCounts() {
  using namespace Impacto::AchievementSystem;

  magic_enum::containers::array<AchievementRarity, size_t> unlockedCounts{};
  size_t totalUnlocked = 0;
  const size_t totalCount =
      AchievementSystem::Implementation->GetAchievementCount();

  switch (Profile::AchievementSystem::Type) {
    case AchievementDataType::Common:
    case AchievementDataType::CHLCC:
    case AchievementDataType::CCLCC: {
      for (size_t id = 0; id < totalCount; id++) {
        const Achievement* ach =
            AchievementSystem::Implementation->GetAchievement(id);
        if (ach == nullptr) continue;
        if (!AchievementSystem::Implementation->IsAchievementUnlocked(id))
          continue;
        totalUnlocked++;
        const CommonAchievement* commonAch =
            static_cast<const CommonAchievement*>(ach);
        unlockedCounts[commonAch->GetRarity()]++;
      }
      break;
    }
    case AchievementDataType::None:
      break;
  }

  const auto setCount = [&unlockedCounts](Label& label,
                                          AchievementRarity rarity) {
    label.SetText(fmt::format("{:d}", unlockedCounts[rarity]),
                  label.Bounds.GetPos(),
                  Profile::CHLCC::TrophyMenu::Get().RarityCountFontSize,
                  RendererOutlineMode::Full, 0);
  };

  setCount(BronzeCountLabel, AchievementRarity::Bronze);
  setCount(SilverCountLabel, AchievementRarity::Silver);
  setCount(GoldCountLabel, AchievementRarity::Gold);
  setCount(PlatinumCountLabel, AchievementRarity::Platinum);

  TrophyCountLabel.SetText(
      fmt::format("{:d}/{:d}", totalUnlocked, totalCount),
      Profile::CHLCC::TrophyMenu::Get().TrophyCountHintLabelPos +
          glm::vec2(TrophyCountHintLabel.Bounds.Width, 0.0f) +
          Profile::CHLCC::TrophyMenu::Get().TrophyCountLabelOffset,
      Profile::CHLCC::TrophyMenu::Get().RarityCountFontSize,
      RendererOutlineMode::Full, 0);
}

void TrophyMenu::Show() {
  if (State != Shown) {
    if (State != Showing) {
      MenuTransition.StartIn();
      FromSystemMenuTransition->StartIn();
    }
    State = Showing;
    if (FocusedMenu != 0) {
      LastFocusedMenu = FocusedMenu;
      LastFocusedMenu->IsFocused = false;
    }
    IsFocused = true;
    FocusedMenu = this;

    const auto& trophyMenu = Profile::CHLCC::TrophyMenu::Get();
    for (size_t i = 0; i < Profile::CHLCC::TrophyMenu::MaxTrophyPages; i++) {
      for (size_t j = 0; j < trophyMenu.EntriesPerPage; j++) {
        const size_t index = i * trophyMenu.EntriesPerPage + j;
        if (index >= AchievementSystem::Implementation->GetAchievementCount())
          break;
        TrophyMenuEntry* entry = new TrophyMenuEntry(index);
        MainItems[i].Add(entry);
      }
    }
    MainItems[CurrentPage].Show();
    if (!TrophyCountHintLabel.Enabled) {
      TrophyCountHintLabel.Enabled = true;
      TrophyCountHintLabel.SetText(Vm::ScriptGetTextTableStrAddress(
                                       trophyMenu.TrophyCountHintTextTableId,
                                       trophyMenu.TrophyCountHintStringNum),
                                   trophyMenu.TrophyCountHintLabelPos,
                                   trophyMenu.TrophyCountFontSize,
                                   RendererOutlineMode::Full, 0);
    }
    UpdateRarityCounts();
  }
}
void TrophyMenu::Hide() {
  if (State != Hidden) {
    if (State != Hiding) {
      MenuTransition.StartOut();
      FromSystemMenuTransition->StartOut();
    }
    State = Hiding;
    if (LastFocusedMenu != 0) {
      FocusedMenu = LastFocusedMenu;
      LastFocusedMenu->IsFocused = true;
    } else {
      FocusedMenu = 0;
    }
    IsFocused = false;
  }
}

void TrophyMenu::Render() {
  if (State == Hidden) return;
  const auto& trophyMenu = Profile::CHLCC::TrophyMenu::Get();
  DrawSubmenu(trophyMenu.BackgroundColor, trophyMenu.CircleSprite,
              trophyMenu.MenuTitleText, trophyMenu.MenuTitleTextAngle, true);

  if (MenuTransition.Progress < 0.22f) return;

  glm::vec2 offset = MenuTransition.GetPageOffset();

  DrawButtonPrompt(trophyMenu.ButtonPromptSprite,
                   trophyMenu.ButtonPromptPosition);

  TrophyCountHintLabel.Move(offset);
  TrophyCountHintLabel.Render();
  TrophyCountHintLabel.Move(-offset);

  TrophyCountLabel.Move(offset);
  TrophyCountLabel.Render();
  TrophyCountLabel.Move(-offset);

  Renderer->DrawSprite(trophyMenu.PlatinumTrophySprite,
                       offset + trophyMenu.PlatinumTrophyPos);
  Renderer->DrawSprite(trophyMenu.GoldTrophySprite,
                       offset + trophyMenu.GoldTrophyPos);
  Renderer->DrawSprite(trophyMenu.SilverTrophySprite,
                       offset + trophyMenu.SilverTrophyPos);
  Renderer->DrawSprite(trophyMenu.BronzeTrophySprite,
                       offset + trophyMenu.BronzeTrophyPos);

  for (Label* countLabel : {&BronzeCountLabel, &SilverCountLabel,
                            &GoldCountLabel, &PlatinumCountLabel}) {
    countLabel->Move(offset);
    countLabel->Render();
    countLabel->Move(-offset);
  }

  Renderer->DrawSprite(trophyMenu.TrophyPageCtBoxSprite,
                       offset + trophyMenu.TrophyPageCtPos);
  Renderer->DrawSprite(trophyMenu.PageNums[CurrentPage + 1],
                       offset + trophyMenu.CurrentPageNumPos);
  Renderer->DrawSprite(trophyMenu.PageNumSeparatorSlash,
                       offset + trophyMenu.PageNumSeparatorPos);
  Renderer->DrawSprite(
      trophyMenu.ReachablePageNums[Profile::CHLCC::TrophyMenu::MaxTrophyPages],
      offset + trophyMenu.MaxPageNumPos);

  MainItems[CurrentPage].Move(offset);
  MainItems[CurrentPage].Render();
  MainItems[CurrentPage].Move(-offset);

  Renderer->DrawSprite(trophyMenu.TrophyEntriesBorderSprite, offset);
}

void TrophyMenu::UpdateInput(float dt) {
  if (IsFocused) {
    if (PADinputButtonWentDown & PAD1DOWN || Input::MouseWheelDeltaY < 0 ||
        PADinputButtonWentDown & PADcustom[8]) {
      if (CurrentPage < 8) {
        MainItems[CurrentPage++].Hide();
        MainItems[CurrentPage].Show();
      }
    } else if (PADinputButtonWentDown & PAD1UP || Input::MouseWheelDeltaY > 0 ||
               PADinputButtonWentDown & PADcustom[7]) {
      if (CurrentPage > 0) {
        MainItems[CurrentPage--].Hide();
        MainItems[CurrentPage].Show();
      }
    }
  }
}

void TrophyMenu::Update(float dt) {
  UpdateInput(dt);

  const int sysMenuCt = ScrWork[SW_SYSMENUCT];
  const int systemMenuCHG = ScrWork[SW_SYSTEMMENUCHG];

  if (ShouldHide(SF_ACHIEVEMENTMENU, State, true)) {
    Hide();
  } else if (ShouldShow(SF_ACHIEVEMENTMENU, State)) {
    Show();
  }

  if (MenuTransition.IsOut() && !GetFlag(SF_ACHIEVEMENTMENU) &&
      systemMenuCHG == 0 && (sysMenuCt == 0 || GetFlag(SF_SYSTEMMENU)) &&
      State == Hiding) {
    State = Hidden;
    for (int i = 0; i < 9; i++) {
      MainItems[i].Clear();
    }
  } else if (MenuTransition.IsIn() && sysMenuCt == 10000 &&
             (systemMenuCHG == 0 || systemMenuCHG == 64) &&
             GetFlag(SF_ACHIEVEMENTMENU) && State == Showing) {
    State = Shown;
  }

  if (State != Hidden) {
    MenuTransition.Update(dt);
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
    UpdateTitles(Profile::CHLCC::TrophyMenu::Get().MenuTitleTextRightPosition,
                 Profile::CHLCC::TrophyMenu::Get().MenuTitleTextLeftPosition);
  }
}

}  // namespace CHLCC
}  // namespace UI
}  // namespace Impacto