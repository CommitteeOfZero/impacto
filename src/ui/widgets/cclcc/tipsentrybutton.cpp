#include "tipsentrybutton.h"

#include "../../../renderer/renderer.h"
#include "../../../profile/dialogue.h"
#include "../../../profile/games/cclcc/tipsmenu.h"
#include "../../../profile/vm.h"
#include "../../../text/text.h"
#include "../../../vm/vm.h"
#include "../../../inputsystem.h"
#include "../../../vm/interface/input.h"
#include "../../../audio/audiosystem.h"

namespace Impacto {
namespace UI {
namespace Widgets {
namespace CCLCC {

using namespace Impacto::TipsSystem;

TipsEntryButton::TipsEntryButton(int tipId, int dispId, RectF const& dest,
                                 Sprite const& highlight, bool isNew)
    : Button(dispId, Sprite(), highlight, highlight, {dest.X, dest.Y}),
      IsNewState(isNew) {
  Id = dispId;
  TipEntryRecord = TipsSystem::GetTipRecord(tipId);
  Enabled = true;
  HighlightOffset = {0, 0};
  PrevUnreadState = TipEntryRecord->IsUnread && !TipEntryRecord->IsLocked;
  const auto& tipsMenu = Profile::CCLCC::TipsMenu::Get();
  TextLayoutPlainString(
      fmt::format("{:03d}.", dispId), TipNumber,
      *Profile::Dialogue::DialogueFont, (float)tipsMenu.TipsEntryNumberFontSize,
      {tipsMenu.TipsMenuDarkTextColor, 0}, 1.0f,
      glm::vec2(Bounds.X, Bounds.Y) + tipsMenu.TipsEntryNumberOffset,
      TextAlignment::Left);
  Vm::Sc3VmThread dummy;
  dummy.ScriptBufferId = TipsSystem::GetTipsScriptBufferCtx().BufferId;
  dummy.UseMSBBuffers = Profile::Vm::UseMsbStrings;
  glm::vec2 nameDest =
      glm::vec2(Bounds.X, Bounds.Y) + tipsMenu.TipsEntryNameOffset;
  dummy.IpOffset = TipEntryRecord->StringAdr[1];
  HasText = true;

  uint32_t initColorName = PrevUnreadState ? tipsMenu.TipsEntryNameUnreadColor
                                           : tipsMenu.TipsMenuDarkTextColor;
  Text = TextLayoutPlainLine(&dummy, 255, *Profile::Dialogue::DialogueFont,
                             (float)tipsMenu.TipsEntryNameFontSize,
                             {initColorName, 0}, 1.0f, nameDest,
                             TextAlignment::Left);

  auto [buffers, bufferId, lockedStrAddr] = Vm::ScriptGetTextTableStrAddress(
      tipsMenu.TipsTextTableIndex, tipsMenu.TipsTextEntryLockedIndex);
  Vm::Sc3Stream lockedStrStream(&buffers[bufferId][lockedStrAddr]);
  TipLockedText = TextLayoutPlainLine(
      lockedStrStream, std::nullopt, *Profile::Dialogue::DialogueFont,
      (float)tipsMenu.TipsEntryNameFontSize, {initColorName, 0}, 1.0f, nameDest,
      TextAlignment::Left);
  HighlightOffset = tipsMenu.TipsEntryHighlightOffset;
  Bounds = dest;
  HoverBounds = dest;
}

void TipsEntryButton::Update(float dt) {
  Button::Update(dt);
  bool curUnreadState = TipEntryRecord->IsUnread && !TipEntryRecord->IsLocked;
  if (PrevUnreadState != curUnreadState) {
    uint32_t colorName =
        curUnreadState
            ? Profile::CCLCC::TipsMenu::Get().TipsEntryNameUnreadColor
            : Profile::CCLCC::TipsMenu::Get().TipsMenuDarkTextColor;
    for (ProcessedTextGlyph& glyph : Text) {
      glyph.Colors = {colorName, 0};
    }
    PrevUnreadState = curUnreadState;
  }
  if (!PrevFocusState && HasFocus)
    Audio::PlayInGroup(Audio::ACG_SE, "sysse", 1, false, 0);
  if (PrevFocusState != HasFocus) {
    PrevFocusState = HasFocus;
  }
}

void TipsEntryButton::UpdateInput(float dt) {
  if (Profile::CCLCC::TipsMenu::Get().TipsTabBounds.Contains(Bounds)) {
    Button::UpdateInput(dt);
  } else {
    Hovered = false;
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

  Profile::Dialogue::DialogueFont->DrawProcessedText(TipNumber, Tint.a,
                                                     RendererOutlineMode::None);
  if (TipEntryRecord->IsLocked) {
    Profile::Dialogue::DialogueFont->DrawProcessedText(
        TipLockedText, Tint.a, RendererOutlineMode::None);
  } else {
    Profile::Dialogue::DialogueFont->DrawProcessedText(
        Text, Tint.a, RendererOutlineMode::None);
    if (IsNewState) {
      Renderer->DrawSprite(
          Profile::CCLCC::TipsMenu::Get().TipsNewSprite,
          glm::vec2{Bounds.X, Bounds.Y} +
              Profile::CCLCC::TipsMenu::Get().TipEntryNewOffset,
          Tint);
    }
  }
}

void TipsEntryButton::Move(glm::vec2 relativePos) {
  Button::Move(relativePos);
  for (size_t i = 0; i < TipNumber.size(); i++) {
    TipNumber[i].DestRect.X += relativePos.x;
    TipNumber[i].DestRect.Y += relativePos.y;
  }
  for (size_t i = 0; i < TipLockedText.size(); i++) {
    TipLockedText[i].DestRect.X += relativePos.x;
    TipLockedText[i].DestRect.Y += relativePos.y;
  }
}

}  // namespace CCLCC
}  // namespace Widgets
}  // namespace UI
}  // namespace Impacto