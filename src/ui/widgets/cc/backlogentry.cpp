#include "backlogentry.h"
#include "../../../renderer/renderer.h"
#include "../../../profile/dialogue.h"
#include "../../../profile/ui/backlogmenu.h"
#include "../../../profile/games/cc/backlogmenu.h"

namespace Impacto {
namespace UI {
namespace Widgets {
namespace CC {

void BacklogEntry::Render() {
  if (AudioId.has_value()) {
    const glm::vec2 textPos = Page.Name.empty()
                                  ? Page.Glyphs[0].DestRect.GetPos()
                                  : Page.Name[0].DestRect.GetPos();

    const auto& backlogMenu = Profile::BacklogMenu::Get();
    RectF bounds = RectF(textPos.x - backlogMenu.VoiceIcon.ScaledWidth() +
                             backlogMenu.VoiceIconOffset.x,
                         textPos.y + backlogMenu.VoiceIconOffset.y,
                         backlogMenu.VoiceIcon.ScaledWidth(),
                         backlogMenu.VoiceIcon.ScaledHeight());
    Sprite mask;
    mask.Sheet = Profile::CC::BacklogMenu::Get().BacklogMaskSheet;
    mask.Bounds = bounds;

    Renderer->DrawMaskedSpriteOverlay(backlogMenu.VoiceIcon, mask, bounds,
                                      (int)(Tint.a * 255), 256, glm::mat4(1.0f),
                                      Tint, false, false);
  }

  Profile::Dialogue::Get().DialogueFont->DrawProcessedText(
      Page.Name, Tint.a, Profile::Dialogue::Get().REVNameOutlineMode,
      &Profile::CC::BacklogMenu::Get().BacklogMaskSheet);

  for (RubyChunk& chunk : Page.RubyChunks) {
    Profile::Dialogue::Get().DialogueFont->DrawProcessedText(
        chunk.Text, Tint.a, Profile::Dialogue::Get().REVOutlineMode,
        &Profile::CC::BacklogMenu::Get().BacklogMaskSheet);
  }

  Profile::Dialogue::Get().DialogueFont->DrawProcessedText(
      Page.Glyphs, Tint.a, Profile::Dialogue::Get().REVOutlineMode,
      &Profile::CC::BacklogMenu::Get().BacklogMaskSheet);
}

}  // namespace CC
}  // namespace Widgets
}  // namespace UI
}  // namespace Impacto