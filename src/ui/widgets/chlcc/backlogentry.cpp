#include "backlogentry.h"
#include "../../../renderer/renderer.h"
#include "../../../profile/dialogue.h"
#include "../../../profile/ui/backlogmenu.h"
#include "../../../profile/games/chlcc/backlogmenu.h"
#include "../backlogentry.h"

namespace Impacto {
namespace UI {
namespace Widgets {
namespace CHLCC {

constexpr std::array<std::string_view, 2> NametagCommonStrings = {
    "【　",
    "　】",
};

BacklogEntry::BacklogEntry(Vm::BufferOffsetContext scrCtx,
                           std::optional<int> audioId, int characterId,
                           glm::vec2 pos)
    : Widgets::BacklogEntry(scrCtx, audioId, characterId, pos) {
  if (!Page.Name.empty()) {
    const auto& dialogue = Profile::Dialogue::Get();
    const float nameFontSize =
        TextModesInfo[dialogue.REVMessageModeIdx].NameGlyphSize.y;
    BeforeNametagLabel.SetText(NametagCommonStrings[0], {0.0f, 0.0f},
                               nameFontSize, dialogue.REVNameOutlineMode,
                               dialogue.REVNameColor);
    NametagLabel.SetText(Page.Name, {0.0f, 0.0f}, dialogue.REVNameOutlineMode);
    AfterNametagLabel.SetText(NametagCommonStrings[1], {0.0f, 0.0f},
                              nameFontSize, dialogue.REVNameOutlineMode,
                              dialogue.REVNameColor);
  }
}

void BacklogEntry::Render() {
  if (AudioId.has_value()) {
    Renderer->DrawSprite(
        Profile::BacklogMenu::Get().VoiceIcon,
        glm::vec2(Profile::BacklogMenu::Get().RenderingBounds.X,
                  Bounds.Y + Profile::BacklogMenu::Get().VoiceIconOffset.y),
        Tint);
  }

  if (!Page.Name.empty()) {
    BeforeNametagLabel.MoveTo({Bounds.X, Bounds.Y});
    NametagLabel.MoveTo(BeforeNametagLabel.Bounds.TopRight());
    AfterNametagLabel.MoveTo(NametagLabel.Bounds.TopRight());

    BeforeNametagLabel.Render();
    NametagLabel.Render();
    AfterNametagLabel.Render();
  }

  Profile::Dialogue::Get().DialogueFont->DrawProcessedText(
      Page.Glyphs, Tint.a, Profile::Dialogue::Get().REVOutlineMode);
  for (RubyChunk& chunk : Page.RubyChunks) {
    Profile::Dialogue::Get().DialogueFont->DrawProcessedText(
        chunk.Text, Tint.a, Profile::Dialogue::Get().REVOutlineMode);
  }
}

}  // namespace CHLCC
}  // namespace Widgets
}  // namespace UI
}  // namespace Impacto