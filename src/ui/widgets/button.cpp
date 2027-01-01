#include "button.h"
#include "../../renderer/renderer.h"
#include "../../inputsystem.h"
#include "../../mem.h"
#include "../../profile/scriptvars.h"
#include "../../vm/interface/input.h"
#include "../../vm/thread.h"
#include "../../profile/vm.h"
#include "../../profile/dialogue.h"

namespace Impacto {
namespace UI {
namespace Widgets {

using namespace Impacto::Profile::ScriptVars;

Button::Button(int id, Sprite const& norm, Sprite const& focused,
               Sprite const& highlight, glm::vec2 pos, RectF hoverBounds) {
  Enabled = true;
  Id = id;
  NormalSprite = norm;
  FocusedSprite = focused;
  HighlightSprite = highlight;
  Bounds = RectF(pos.x, pos.y, NormalSprite.Bounds.Width,
                 NormalSprite.Bounds.Height);
  HoverBounds = hoverBounds;
}

void Button::UpdateInput(float dt) {
  using namespace Impacto::Vm::Interface;

  if (!Enabled) return;
  const RectF& bounds = (HoverBounds != RectF{}) ? HoverBounds : Bounds;
  const bool useCursor = (Input::CurrentInputDevice == Input::Device::Mouse ||
                          Input::CurrentInputDevice == Input::Device::Touch);
  if (useCursor && Input::PrevMousePos != Input::CurMousePos) {
    Hovered = bounds.ContainsPoint(Input::CurMousePos);
  }

  const bool isClicked =
      GetControlState(ControlType::OK, InputDownType::WentDown);
  if (OnClickHandler && HasFocus && isClicked &&
      (!useCursor || (Hovered && bounds.ContainsPoint(Input::InitMousePos)))) {
    OnClickHandler(this);
  }
}

void Button::Render() {
  if (HasFocus) {
    const RectF dest =
        HighlightSprite.ScaledBounds()
            .Scale({Bounds.Width / HighlightSprite.ScaledWidth(), 1.0f},
                   {0.0f, 0.0f})
            .Translate(Bounds.GetPos() + HighlightOffset);
    Renderer->DrawSprite(HighlightSprite, dest, Tint);
  }

  if (IsLocked) {
    Renderer->DrawSprite(LockedSprite, glm::vec2(Bounds.X, Bounds.Y), Tint);
  } else if (HasFocus && Enabled) {
    Renderer->DrawSprite(FocusedSprite, glm::vec2(Bounds.X, Bounds.Y), Tint);
  } else if (Enabled) {
    Renderer->DrawSprite(NormalSprite, glm::vec2(Bounds.X, Bounds.Y), Tint);
  } else {
    Renderer->DrawSprite(DisabledSprite, glm::vec2(Bounds.X, Bounds.Y), Tint);
  }

  if (HasText) {
    Profile::Dialogue::Get().DialogueFont->DrawProcessedText(Text, Tint.a,
                                                             OutlineMode);
  }
}

void Button::SetText(Vm::BufferOffsetContext scrCtx, float fontSize,
                     RendererOutlineMode outlineMode,
                     DialogueColorPair colorPair) {
  HasText = true;
  Impacto::Vm::Sc3VmThread dummy;
  dummy.IpOffset = scrCtx.IpOffset;
  dummy.ScriptBufferId = scrCtx.BufferId;
  dummy.UseMSBBuffers = Profile::Vm::Get().UseMsbStrings;
  Text = TextLayoutPlainLine(
      &dummy, 255, *Profile::Dialogue::Get().DialogueFont, fontSize, colorPair,
      1.0f, glm::vec2(Bounds.X, Bounds.Y), TextAlignment::Left);
  OutlineMode = outlineMode;
  Bounds = GetTextBounds(Text);
  HoverBounds = Bounds;
}
void Button::SetText(Vm::BufferOffsetContext scrCtx, float fontSize,
                     RendererOutlineMode outlineMode, int colorIndex) {
  SetText(scrCtx, fontSize, outlineMode,
          Profile::Dialogue::Get().ColorTable[colorIndex]);
}

void Button::SetText(Vm::Sc3Stream& stream, float fontSize,
                     RendererOutlineMode outlineMode,
                     DialogueColorPair colorPair) {
  HasText = true;
  Text = TextLayoutPlainLine(
      stream, 255, *Profile::Dialogue::Get().DialogueFont, fontSize, colorPair,
      1.0f, glm::vec2(Bounds.X, Bounds.Y), TextAlignment::Left);
  OutlineMode = outlineMode;
  Bounds = GetTextBounds(Text);
  HoverBounds = Bounds;
}

void Button::SetText(Vm::Sc3Stream& stream, float fontSize,
                     RendererOutlineMode outlineMode, int colorIndex) {
  SetText(stream, fontSize, outlineMode,
          Profile::Dialogue::Get().ColorTable[colorIndex]);
}

void Button::SetText(std::vector<ProcessedTextGlyph> text, float textWidth,
                     float fontSize, RendererOutlineMode outlineMode) {
  HasText = true;
  Text = std::move(text);
  TextWidth = textWidth;
  OutlineMode = outlineMode;
  Bounds = GetTextBounds(Text);
  HoverBounds = Bounds;
}

void Button::Move(glm::vec2 relativePosition) {
  if (HasText) {
    for (ProcessedTextGlyph& glyph : Text) {
      glyph.Move(relativePosition);
    }
  }
  Widget::Move(relativePosition);
  if (HoverBounds != RectF{}) HoverBounds += relativePosition;
}

}  // namespace Widgets
}  // namespace UI
}  // namespace Impacto