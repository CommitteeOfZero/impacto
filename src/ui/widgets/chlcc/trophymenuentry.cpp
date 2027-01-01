#include "trophymenuentry.h"

#include <cassert>

#include "../../../data/achievementsystem.h"
#include "../../../data/achievementsystemcommon.h"
#include "../../../games/chlcc/trophymenu.h"
#include "../../../profile/games/chlcc/trophymenu.h"

namespace Impacto {
namespace UI {
namespace Widgets {
namespace CHLCC {

using namespace Impacto::AchievementSystem;

TrophyMenuEntry::TrophyMenuEntry(size_t achievementId)
    : AchievementId(achievementId) {
  const auto& trophyMenu = Profile::CHLCC::TrophyMenu::Get();
  Bounds.SetPos(
      trophyMenu.FirstEntryPos +
      glm::vec2(0.0f, trophyMenu.EntryHeight *
                          (AchievementId % trophyMenu.EntriesPerPage)));

  const Achievement* ach =
      AchievementSystem::Implementation->GetAchievement(AchievementId);
  assert(ach != nullptr);
  const bool unlocked =
      AchievementSystem::Implementation->IsAchievementUnlocked(AchievementId);
  const bool revealed = unlocked || !ach->Hidden();
  const size_t textColorIndex =
      unlocked ? 0 : trophyMenu.EntryLockedTextColorIndex;
  if (!revealed) {
    NameLabel = Label(
        Vm::ScriptGetTextTableStrAddress(trophyMenu.EntryDefaultNameTextTableId,
                                         trophyMenu.EntryDefaultNameStringNum),
        Bounds.GetPos() + trophyMenu.EntryNameOffset,
        trophyMenu.EntryNameFontSize, RendererOutlineMode::BottomRight,
        textColorIndex);
    DescriptionLabel =
        Label("", Bounds.GetPos() + trophyMenu.EntryDescriptionOffset,
              trophyMenu.EntryDescriptionFontSize,
              RendererOutlineMode::BottomRight, textColorIndex);
    Icon = trophyMenu.DefaultTrophyIconSprite;
  } else {
    NameLabel = Label(ach->Name(), Bounds.GetPos() + trophyMenu.EntryNameOffset,
                      trophyMenu.EntryNameFontSize,
                      RendererOutlineMode::BottomRight, textColorIndex);
    DescriptionLabel = Label(
        ach->Description(), Bounds.GetPos() + trophyMenu.EntryDescriptionOffset,
        trophyMenu.EntryDescriptionFontSize, RendererOutlineMode::BottomRight,
        textColorIndex);
    Icon = unlocked ? ach->Icon() : trophyMenu.DefaultTrophyIconSprite;
  }
  IconDest = RectF{Bounds.X, Bounds.Y,
                   trophyMenu.DefaultTrophyIconSprite.ScaledWidth(),
                   trophyMenu.DefaultTrophyIconSprite.ScaledHeight()} +
             trophyMenu.EntryIconOffset;

  AchievementRarity rarity = AchievementRarity::Bronze;
  const auto* commonAch = static_cast<const CommonAchievement*>(ach);
  rarity = commonAch->GetRarity();
  switch (rarity) {
    case AchievementRarity::Platinum:
      RarityIcon = trophyMenu.PlatinumTrophySprite;
      break;
    case AchievementRarity::Gold:
      RarityIcon = trophyMenu.GoldTrophySprite;
      break;
    case AchievementRarity::Silver:
      RarityIcon = trophyMenu.SilverTrophySprite;
      break;
    case AchievementRarity::Bronze:
    default:
      RarityIcon = trophyMenu.BronzeTrophySprite;
      break;
  }
  RarityIconDest = RectF{Bounds.X, Bounds.Y, RarityIcon.ScaledWidth(),
                         RarityIcon.ScaledHeight()} +
                   trophyMenu.EntryRarityIconOffset;
  RarityIconTint = revealed ? glm::vec4{1.0f, 1.0f, 1.0f, 1.0f}
                            : glm::vec4{0.0f, 0.0f, 0.0f, 1.0f};
};

void TrophyMenuEntry::Render() {
  Renderer->DrawSprite(
      Profile::CHLCC::TrophyMenu::Get().TrophyEntryCardSprite,
      Bounds.GetPos() + Profile::CHLCC::TrophyMenu::Get().EntryCardOffset);
  Renderer->DrawSprite(Icon, IconDest);
  Renderer->DrawSprite(RarityIcon, RarityIconDest, RarityIconTint);

  NameLabel.Render();
  DescriptionLabel.Render();
}

void TrophyMenuEntry::Move(glm::vec2 relativePosition) {
  Widget::Move(relativePosition);

  NameLabel.Move(relativePosition);
  DescriptionLabel.Move(relativePosition);
  IconDest += relativePosition;
  RarityIconDest += relativePosition;
}

}  // namespace CHLCC
}  // namespace Widgets
}  // namespace UI
}  // namespace Impacto