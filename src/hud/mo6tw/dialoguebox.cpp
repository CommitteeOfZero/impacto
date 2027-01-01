#include "dialoguebox.h"

#include "../../renderer/renderer.h"
#include "../../text/dialoguepage.h"
#include "../../profile/dialogue.h"
#include "../../profile/game.h"
#include "../../profile/games/mo6tw/dialoguebox.h"
#include "../../mem.h"
#include "../../profile/scriptvars.h"

namespace Impacto {
namespace MO6TW {

using namespace Impacto::Profile::ScriptVars;

void DialogueBox::Render(const DialoguePageMode mode, const NameInfo& nameInfo,
                         glm::vec4 tint) {
  tint = glm::vec4(glm::vec3(ScrWorkGetColor(SW_MESWINDOW_COLOR)), tint.a);

  if (mode == DPM_ADV) {
    const auto& dialogueBox = Profile::MO6TW::DialogueBox::Get();
    Renderer->DrawSprite(dialogueBox.ADVBoxPartLeft,
                         dialogueBox.ADVBoxPartLeftPos, tint);
    Renderer->DrawSprite(Profile::Dialogue::Get().ADVBoxSprite,
                         Profile::Dialogue::Get().ADVBoxPos, tint);
    Renderer->DrawSprite(dialogueBox.ADVBoxPartRight,
                         dialogueBox.ADVBoxPartRightPos, tint);
    Renderer->DrawSprite(dialogueBox.ADVBoxDecoration,
                         dialogueBox.ADVBoxDecorationPos, tint);

    NametagDisplayInst->Render(nameInfo, tint);

  } else if (mode == DPM_NVL) {
    glm::vec4 nvlBoxTint(0.0f, 0.0f, 0.0f,
                         tint.a * Profile::Dialogue::Get().NVLBoxMaxOpacity);
    Renderer->DrawQuad(RectF(0, 0, Profile::Game::Get().DesignWidth,
                             Profile::Game::Get().DesignHeight),
                       nvlBoxTint);
  }
}

}  // namespace MO6TW
}  // namespace Impacto