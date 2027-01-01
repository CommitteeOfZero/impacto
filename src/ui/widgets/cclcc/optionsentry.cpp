#include "optionsentry.h"

#include "../../../profile/games/cclcc/optionsmenu.h"
#include "../../../renderer/renderer.h"
#include "../../../vm/interface/input.h"
#include "../../../audio/audiosystem.h"

using namespace Impacto::Vm::Interface;

namespace Impacto {
namespace UI {
namespace Widgets {
namespace CCLCC {

OptionsEntry::OptionsEntry(const Sprite& label, glm::vec2 pos,
                           glm::vec4 highlightTint,
                           std::function<void(OptionsEntry*)> select,
                           std::function<void(Widget*)> highlight)
    : Select(select),
      Highlight(highlight),
      LabelSprite(label),
      HighlightTint(highlightTint) {
  Bounds = RectF(pos.x, pos.y,
                 Profile::CCLCC::OptionsMenu::Get().LabelOffset.x +
                     LabelSprite.ScaledWidth(),
                 Profile::CCLCC::OptionsMenu::Get().LabelOffset.y +
                     LabelSprite.ScaledHeight());

  std::function<void(ClickArea*)> onClick = [this](auto* btn) {
    return EntryButtonOnClick(btn);
  };
  EntryButton = ClickArea(0, Bounds, onClick);
}

void OptionsEntry::Render() {
  HighlightTint.a = Tint.a;

  const auto& optionsMenu = Profile::CCLCC::OptionsMenu::Get();
  if (HasFocus) {
    RectF highlightBoundBox(Bounds.X, Bounds.Y, optionsMenu.EntryDimensions.x,
                            optionsMenu.EntryDimensions.y);
    Renderer->DrawQuad(highlightBoundBox, HighlightTint);
    Renderer->DrawQuad(
        RectF(highlightBoundBox.X + 2.0f, highlightBoundBox.Y + 2.0f,
              highlightBoundBox.Width - 4.0f, highlightBoundBox.Height - 4.0f),
        glm::vec4(1.0f, 1.0f, 1.0f, Tint.a));

    Renderer->DrawSprite(optionsMenu.PointerSprite,
                         Bounds.GetPos() + optionsMenu.PointerOffset, Tint);
  }

  Renderer->DrawSprite(LabelSprite, Bounds.GetPos() + optionsMenu.LabelOffset,
                       Selected ? Tint : glm::vec4(0.0f, 0.0f, 0.0f, Tint.a));
}

void OptionsEntry::Update(float dt) {
  Widget::Update(dt);

  EntryButton.Update(dt);
}

void OptionsEntry::UpdateInput(float dt) {
  const bool wasHovered = EntryButton.Hovered;
  EntryButton.UpdateInput(dt);
  if (!HasFocus && !wasHovered && EntryButton.Hovered) {
    Audio::PlayInGroup(Audio::ACG_SE, "sysse", 1, false, 0.0f);
    Highlight(this);
  }

  if (!HasFocus) return;

  if (PADinputButtonWentDown & PAD1A) {
    Selected = !Selected;
    Audio::PlayInGroup(Audio::ACG_SE, "sysse", 2, false, 0.0f);
    return;
  }

  if (Selected && PADinputButtonWentDown & PAD1B) {
    Selected = false;
    Audio::PlayInGroup(Audio::ACG_SE, "sysse", 3, false, 0.0f);
    return;
  }
}

void OptionsEntry::Show() { EntryButton.Show(); }

void OptionsEntry::Hide() {
  Widget::Hide();
  EntryButton.Hide();
  Selected = false;
}

void OptionsEntry::Move(glm::vec2 relativePos) {
  Widget::Move(relativePos);
  EntryButton.Move(relativePos);
}

void OptionsEntry::EntryButtonOnClick(ClickArea* target) {
  if (Selected) return;

  Audio::PlayInGroup(Audio::ACG_SE, "sysse", 2, false, 0.0f);
  Select(this);
}

}  // namespace CCLCC
}  // namespace Widgets
}  // namespace UI
}  // namespace Impacto