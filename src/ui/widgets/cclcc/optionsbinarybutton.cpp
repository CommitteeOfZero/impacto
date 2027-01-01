#include "optionsbinarybutton.h"

#include "../../../profile/games/cclcc/optionsmenu.h"
#include "../../../renderer/renderer.h"
#include "../../../vm/interface/input.h"
#include "../../../inputsystem.h"
#include "../../../audio/audiosystem.h"

using namespace Impacto::Vm::Interface;

namespace Impacto {
namespace UI {
namespace Widgets {
namespace CCLCC {

OptionsBinaryButton::OptionsBinaryButton(
    bool& value, const Sprite& box, const Sprite& trueLabel,
    const Sprite& falseLabel, const Sprite& label, glm::vec2 pos,
    glm::vec4 highlightTint, std::function<void(OptionsEntry*)> select,
    std::function<void(Widget*)> highlight)
    : OptionsEntry(label, pos, highlightTint, select, highlight),
      TrueSprite(trueLabel),
      FalseSprite(falseLabel),
      BoxSprite(box),
      State(value) {
  Bounds.Width = Profile::CCLCC::OptionsMenu::Get().BinaryBoxOffset.x +
                 BoxSprite.ScaledWidth();
  EntryButton.Bounds.Width = Bounds.Width;

  glm::vec2 truePosition =
      pos + Profile::CCLCC::OptionsMenu::Get().BinaryBoxOffset;
  TrueButton =
      ClickArea(0,
                RectF(truePosition.x, truePosition.y, TrueSprite.ScaledWidth(),
                      TrueSprite.ScaledHeight()),
                [this](auto* btn) { return TrueOnClick(btn); });
  FalseButton = ClickArea(
      0, TrueButton.Bounds + glm::vec2(box.ScaledWidth() / 2.0f, 0.0f),
      [this](auto* btn) { return FalseOnClick(btn); });
}

void OptionsBinaryButton::Render() {
  OptionsEntry::Render();

  RectF highlightBounds(0.0f, 0.0f, BoxSprite.ScaledWidth() / 2,
                        BoxSprite.ScaledHeight());
  glm::vec2 highlightPos = ((State) ? TrueButton : FalseButton).Bounds.GetPos();
  highlightBounds.X = highlightPos.x;
  highlightBounds.Y = highlightPos.y;

  Renderer->DrawQuad(highlightBounds, HighlightTint);
  Renderer->DrawSprite(BoxSprite, TrueButton.Bounds.GetPos(), Tint);

  Renderer->DrawSprite(TrueSprite, TrueButton.Bounds.GetPos(), Tint, !State);
  Renderer->DrawSprite(FalseSprite, FalseButton.Bounds.GetPos(), Tint, State);
}

void OptionsBinaryButton::Update(float dt) {
  OptionsEntry::Update(dt);

  TrueButton.Update(dt);
  FalseButton.Update(dt);
}

void OptionsBinaryButton::UpdateInput(float dt) {
  // Handle mouse/touch input
  TrueButton.UpdateInput(dt);
  FalseButton.UpdateInput(dt);

  OptionsEntry::UpdateInput(dt);

  if (!Selected) return;

  // Handle keyboard/controller input
  if (PADinputButtonWentDown & (PAD1LEFT | PAD1RIGHT)) {
    const bool newState = PADinputButtonWentDown & PAD1LEFT;

    if (State != newState)
      Audio::PlayInGroup(Audio::ACG_SE, "sysse", 1, false, 0.0f);

    State = newState;
  }
}

void OptionsBinaryButton::Show() {
  OptionsEntry::Show();

  TrueButton.Show();
  FalseButton.Show();
}

void OptionsBinaryButton::Hide() {
  OptionsEntry::Hide();

  TrueButton.Hide();
  FalseButton.Hide();
}

void OptionsBinaryButton::Move(glm::vec2 relativePos) {
  OptionsEntry::Move(relativePos);
  TrueButton.Move(relativePos);
  FalseButton.Move(relativePos);
}

void OptionsBinaryButton::TrueOnClick(ClickArea* target) {
  if (Selected && State != true)
    Audio::PlayInGroup(Audio::ACG_SE, "sysse", 1, false, 0.0f);

  State = true;
}

void OptionsBinaryButton::FalseOnClick(ClickArea* target) {
  if (Selected && State != false)
    Audio::PlayInGroup(Audio::ACG_SE, "sysse", 1, false, 0.0f);

  State = false;
}

}  // namespace CCLCC
}  // namespace Widgets
}  // namespace UI
}  // namespace Impacto