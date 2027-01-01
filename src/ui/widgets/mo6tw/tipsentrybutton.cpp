#include "tipsentrybutton.h"

#include "../../../renderer/renderer.h"
#include "../../../profile/dialogue.h"
#include "../../../profile/games/mo6tw/tipsmenu.h"
#include "../../../text/text.h"
#include "../../../vm/vm.h"

namespace Impacto {
namespace UI {
namespace Widgets {
namespace MO6TW {

using namespace Impacto::TipsSystem;

TipsEntryButton::TipsEntryButton(int id, TipsDataRecord* tipRecord,
                                 RectF const& dest, Sprite const& highlight) {
  Id = id;
  TipEntryRecord = tipRecord;
  Bounds = dest;
  HighlightSprite = highlight;
  Enabled = true;
  const auto& tipsMenu = Profile::MO6TW::TipsMenu::Get();
  HighlightOffset = tipsMenu.TipListEntryHighlightOffset;
  PrevUnreadState = TipEntryRecord->IsUnread;
  const auto& dialogue = Profile::Dialogue::Get();
  TextLayoutPlainString(fmt::format("{:3d}.", tipRecord->Id + 1), TipNumber,
                        *dialogue.DialogueFont, tipsMenu.TipListEntryFontSize,
                        dialogue.ColorTable[tipsMenu.DefaultColorIndex], 1.0f,
                        glm::vec2(Bounds.X, Bounds.Y), TextAlignment::Left);
  Vm::Sc3VmThread dummy;
  dummy.IpOffset = tipRecord->StringAdr[0];
  dummy.ScriptBufferId = TipsSystem::GetTipsScriptBufferCtx().BufferId;
  Text = TextLayoutPlainLine(
      &dummy, 255, *dialogue.DialogueFont, tipsMenu.TipListEntryFontSize,
      dialogue.ColorTable[tipsMenu.DefaultColorIndex], 1.0f,
      glm::vec2(Bounds.X + tipsMenu.TipListEntryNameXOffset, Bounds.Y),
      TextAlignment::Left);
  NewText = TextLayoutPlainString(
      tipsMenu.TipListEntryNewText, *dialogue.DialogueFont,
      tipsMenu.TipListEntryFontSize,
      dialogue.ColorTable[tipsMenu.DefaultColorIndex], 1.0f,
      glm::vec2(Bounds.X + tipsMenu.TipListEntryNewOffset, Bounds.Y),
      TextAlignment::Left);
  auto lockedScrPos = Vm::ScriptGetTextTableStrAddress(
      tipsMenu.TipListEntryLockedTable, tipsMenu.TipListEntryLockedIndex);
  dummy.IpOffset = lockedScrPos.IpOffset;
  dummy.ScriptBufferId = lockedScrPos.BufferId;
  TipLockedText = TextLayoutPlainLine(
      &dummy, 255, *dialogue.DialogueFont, tipsMenu.TipListEntryFontSize,
      dialogue.ColorTable[tipsMenu.UnreadColorIndex], 1.0f,
      glm::vec2(Bounds.X + tipsMenu.TipListEntryNameXOffset, Bounds.Y),
      TextAlignment::Left);
}

void TipsEntryButton::Update(float dt) {
  Button::Update(dt);
  if (PrevUnreadState != TipEntryRecord->IsUnread) {
    int colorIndex = Profile::MO6TW::TipsMenu::Get().DefaultColorIndex;
    if (TipEntryRecord->IsUnread) {
      colorIndex = Profile::MO6TW::TipsMenu::Get().UnreadColorIndex;
    }
    for (ProcessedTextGlyph& glyph : Text) {
      glyph.Colors = Profile::Dialogue::Get().ColorTable[colorIndex];
    }
    PrevUnreadState = TipEntryRecord->IsUnread;
  }
}

void TipsEntryButton::Render() {
  if (HasFocus) {
    const RectF dest =
        HighlightSprite.ScaledBounds()
            .Scale({Bounds.Width / HighlightSprite.ScaledWidth(), 1.0f},
                   {0.0f, 0.0f})
            .Translate(Bounds.GetPos() + HighlightOffset);
    Renderer->DrawSprite(HighlightSprite, dest, Tint);
  }

  Profile::Dialogue::Get().DialogueFont->DrawProcessedText(
      TipNumber, Tint.a, RendererOutlineMode::Full);
  if (TipEntryRecord->IsLocked) {
    Profile::Dialogue::Get().DialogueFont->DrawProcessedText(
        TipLockedText, Tint.a, RendererOutlineMode::Full);
  } else {
    Profile::Dialogue::Get().DialogueFont->DrawProcessedText(
        Text, Tint.a, RendererOutlineMode::Full);
    if (TipEntryRecord->IsNew) {
      Profile::Dialogue::Get().DialogueFont->DrawProcessedText(
          NewText, Tint.a, RendererOutlineMode::Full);
    }
  }
}

}  // namespace MO6TW
}  // namespace Widgets
}  // namespace UI
}  // namespace Impacto