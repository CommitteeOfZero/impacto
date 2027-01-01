#include "tipsentrybutton.h"

#include "../../../renderer/renderer.h"
#include "../../../profile/dialogue.h"
#include "../../../profile/games/chlcc/tipsmenu.h"
#include "../../../profile/vm.h"
#include "../../../text/text.h"
#include "../../../vm/vm.h"
#include "../../../inputsystem.h"
#include "../../../vm/interface/input.h"

namespace Impacto {
namespace UI {
namespace Widgets {
namespace CHLCC {

using namespace Impacto::TipsSystem;

TipsEntryButton::TipsEntryButton(int id, TipsDataRecord* tipRecord,
                                 RectF const& dest, Sprite const& highlight)
    : TipEntryRecord(tipRecord), PrevUnreadState(tipRecord->IsUnread) {
  Id = id;
  Bounds = dest;
  HighlightSprite = highlight;
  Enabled = true;
  HasText = true;
  HighlightOffset = {0.0f, 0.0f};
  const auto& tipsMenu = Profile::CHLCC::TipsMenu::Get();
  TextLayoutPlainString(
      fmt::format("{:3d}.", id + 1), TipNumber,
      *Profile::Dialogue::Get().DialogueFont, tipsMenu.TipListEntryFontSize,
      Profile::Dialogue::Get().ColorTable[tipsMenu.DefaultColorIndex], 1.0f,
      glm::vec2(Bounds.X + tipsMenu.TipListEntryNameXOffset - 5.0f +
                    tipsMenu.TipListEntryTextOffsetX,
                Bounds.Y),
      TextAlignment::Right);

  Vm::Sc3VmThread dummy;
  dummy.IpOffset = tipRecord->StringAdr[0];
  dummy.ScriptBufferId = TipsSystem::GetTipsScriptBufferCtx().BufferId;
  dummy.UseMSBBuffers = Profile::Vm::Get().UseMsbStrings;
  auto textColorIndex = (tipRecord->IsUnread) ? tipsMenu.UnreadColorIndex
                                              : tipsMenu.DefaultColorIndex;
  Text = TextLayoutPlainLine(
      &dummy, 255, *Profile::Dialogue::Get().DialogueFont,
      tipsMenu.TipListEntryFontSize,
      Profile::Dialogue::Get().ColorTable[textColorIndex], 1.0f,
      glm::vec2(Bounds.X + tipsMenu.TipListEntryNameXOffset +
                    tipsMenu.TipListEntryTextOffsetX,
                Bounds.Y),
      TextAlignment::Left);

  auto lockedScrPos = Vm::ScriptGetTextTableStrAddress(
      tipsMenu.TipsStringTable, tipsMenu.LockedTipsIndex);
  Vm::Sc3Stream lockedStrStream(
      &lockedScrPos.Buffers[lockedScrPos.BufferId][lockedScrPos.IpOffset]);
  TextLayoutPlainLine(
      lockedStrStream, TipLockedText, *Profile::Dialogue::Get().DialogueFont,
      tipsMenu.TipListEntryFontSize,
      Profile::Dialogue::Get().ColorTable[tipsMenu.UnreadColorIndex], 1.0f,
      glm::vec2(Bounds.X + tipsMenu.TipListEntryNameXOffset +
                    tipsMenu.TipListEntryTextOffsetX,
                Bounds.Y),
      TextAlignment::Left);
}

void TipsEntryButton::Move(glm::vec2 relativePos) {
  Button::Move(relativePos);
  for (size_t i = 0; i < TipNumber.size(); i++) {
    TipNumber[i].DestRect += relativePos;
  }
  for (size_t i = 0; i < TipLockedText.size(); i++) {
    TipLockedText[i].DestRect += relativePos;
  }
}

void TipsEntryButton::Update(float dt) {
  Button::Update(dt);
  if (PrevUnreadState != TipEntryRecord->IsUnread) {
    int colorIndex = Profile::CHLCC::TipsMenu::Get().DefaultColorIndex;
    if (TipEntryRecord->IsUnread) {
      colorIndex = Profile::CHLCC::TipsMenu::Get().UnreadColorIndex;
    }
    for (ProcessedTextGlyph& glyph : Text) {
      glyph.Colors = Profile::Dialogue::Get().ColorTable[colorIndex];
    }
    PrevUnreadState = TipEntryRecord->IsUnread;
  }
}

void TipsEntryButton::Render() {
  const auto& tipsMenu = Profile::CHLCC::TipsMenu::Get();
  if (HasFocus) {
    Renderer->DrawSprite(HighlightSprite, Bounds.GetPos() + HighlightOffset,
                         Tint);
    Renderer->DrawSprite(
        tipsMenu.TipsEntryHighlightDot,
        Bounds.GetPos() + HighlightOffset + tipsMenu.TipsListEntryDotOffset,
        Tint);
  }

  Profile::Dialogue::Get().DialogueFont->DrawProcessedText(
      TipNumber, Tint.a, RendererOutlineMode::BottomRight);
  if (TipEntryRecord->IsLocked) {
    Profile::Dialogue::Get().DialogueFont->DrawProcessedText(
        TipLockedText, Tint.a, RendererOutlineMode::BottomRight);
  } else {
    Profile::Dialogue::Get().DialogueFont->DrawProcessedText(
        Text, Tint.a, RendererOutlineMode::BottomRight);
    if (TipEntryRecord->IsNew) {
      Renderer->DrawSprite(tipsMenu.TipsEntryNewDot,
                           Bounds.GetPos() + tipsMenu.TipsListNewDotOffset,
                           Tint);
    }
  }
}

}  // namespace CHLCC
}  // namespace Widgets
}  // namespace UI
}  // namespace Impacto