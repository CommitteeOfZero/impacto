#include "trackselectbutton.h"
#include "../../../renderer/renderer.h"
#include "../../../profile/games/chlcc/musicmenu.h"

namespace Impacto {
namespace UI {
namespace Widgets {
namespace CHLCC {

TrackSelectButton::TrackSelectButton(int id, Sprite const& focused,
                                     glm::vec2 pos, glm::vec2 numOffset,
                                     glm::vec2 trackOffset,
                                     glm::vec2 artistOffset)
    : Button(id, Sprite(), focused, Sprite(), pos),
      TrackNumPos(pos + numOffset),
      TrackTextOffset(trackOffset),
      ArtistTextOffset(artistOffset) {
  const std::string label = fmt::sprintf("%02d", id + 1);
  TrackNum = Label(label, TrackNumPos, 20, RendererOutlineMode::None, 0);
  HasText = true;
  Bounds = RectF(pos.x, pos.y, FocusedSprite.Bounds.Width - pos.x,
                 Profile::CHLCC::MusicMenu::Get().TrackOffset.y);
}

void TrackSelectButton::SetTrackText(Vm::BufferOffsetContext strAdr) {
  TrackName = Label(strAdr, Bounds.GetPos() + TrackTextOffset, 20,
                    RendererOutlineMode::None, 0);
}

void TrackSelectButton::SetArtistText(Vm::BufferOffsetContext strAdr) {
  Artist = Label(strAdr, Bounds.GetPos() + ArtistTextOffset, 20,
                 RendererOutlineMode::None, 0);
}

void TrackSelectButton::Render() {
  if (HasFocus) {
    // adjusts sprite height to prevent visual bug tied to mouse support (1px of
    // out of bounds highlight sprite can be visible)
    RectF dest = RectF(0, Bounds.Y, FocusedSprite.ScaledWidth(),
                       Profile::CHLCC::MusicMenu::Get().TrackOffset.y);
    Renderer->DrawSprite(FocusedSprite, dest);
  }

  TrackNum.Render();
  TrackName.Render();
  Artist.Render();
}

void TrackSelectButton::Move(const glm::vec2 offset) {
  Button::Move(offset);
  TrackNum.Move(offset);
  TrackName.Move(offset);
  Artist.Move(offset);
}

}  // namespace CHLCC
}  // namespace Widgets
}  // namespace UI
}  // namespace Impacto
