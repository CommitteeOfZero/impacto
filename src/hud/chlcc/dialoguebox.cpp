#include "dialoguebox.h"

#include "../../renderer/renderer.h"
#include "../../text/dialoguepage.h"
#include "../../profile/dialogue.h"
#include "../../profile/game.h"
#include "../../profile/games/chlcc/dialoguebox.h"
#include "../../mem.h"
#include "../../profile/scriptvars.h"
#include "../../log.h"

namespace Impacto {
namespace CHLCC {

using namespace Impacto::Profile::ScriptVars;

void DialogueBox::Render(const DialoguePageMode mode, const NameInfo& nameInfo,
                         glm::vec4 tint) {
  const glm::vec2 posOfs = {
      ScrWork[SW_MESWIN0POSX_OFS + 2 * ParentPage.get().Id],
      ScrWork[SW_MESWIN0POSY_OFS + 2 * ParentPage.get().Id]};

  switch (mode) {
    case DPM_ADV: {
      tint = {1.0f, 1.0f, 1.0f, tint.a};
      const Sprite advBoxSprite =
          ScrWork[SW_MESWINDOW_COLOR] == 1
              ? Profile::CHLCC::DialogueBox::Get().SecondaryADVBoxSprite
              : Profile::Dialogue::Get().ADVBoxSprite;
      Renderer->DrawSprite(advBoxSprite,
                           Profile::Dialogue::Get().ADVBoxPos + posOfs, tint);

      NametagDisplayInst->Render(nameInfo, tint);
    } break;

    case DPM_REV: {
      const glm::vec2 pos =
          (ScrWork[SW_MESWIN0TYPE +
                   ParentPage.get().Id *
                       Profile::Vm::Get().ScrWorkMesStructSize] &
                   +MesWinTypeBit::UseScrWorkPos
               ? GetScrWorkPos()
               : ParentPage.get().GetTextModeInfo().WindowPos) +
          Profile::CHLCC::DialogueBox::Get().ErinBoxPos - posOfs;

      Renderer->DrawSprite(Profile::CHLCC::DialogueBox::Get().ErinBoxSprite,
                           pos, {1.0f, 1.0f, 1.0f, tint.a});
    } break;

    case DPM_NVL: {
      glm::vec4 nvlBoxTint(0.0f, 0.0f, 0.0f,
                           tint.a * Profile::Dialogue::Get().NVLBoxMaxOpacity);
      Renderer->DrawQuad(RectF(0, 0, Profile::Game::Get().DesignWidth,
                               Profile::Game::Get().DesignHeight),
                         nvlBoxTint);
    } break;

    default:
      ImpLogSlow(LogLevel::Warning, LogChannel::General,
                 "Unexpected dialogue page mode {:d} when rendering Chaos;Head "
                 "LCC dialogue box",
                 static_cast<int>(mode));
      break;
  }
}

}  // namespace CHLCC
}  // namespace Impacto