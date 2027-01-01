#include "dialoguebox.h"

#include "../nametagdisplay.h"
#include "../../text/dialoguepage.h"
#include "../../renderer/renderer.h"
#include "../../profile/dialogue.h"
#include "../../profile/game.h"
#include "../../profile/games/cc/dialoguebox.h"
#include "../../mem.h"
#include "../../profile/scriptvars.h"
#include "../../log.h"

namespace Impacto {
namespace CC {

using namespace Impacto::Profile::ScriptVars;

DialogueBox::DialogueBox(const DialoguePage& page)
    : Impacto::DialogueBox(page) {
  TextBoxEffect.DurationIn =
      Profile::CC::DialogueBox::Get().ADVBoxEffectDuration;
  TextBoxEffect.LoopMode = AnimationLoopMode::Loop;
  TextBoxEffect.StartIn();
}

void DialogueBox::Update(float dt) {
  Impacto::DialogueBox::Update(dt);
  TextBoxEffect.Update(dt);
}

void DialogueBox::Render(const DialoguePageMode mode, const NameInfo& nameInfo,
                         const glm::vec4 tint) {
  switch (mode) {
    case DPM_ADV: {
      Renderer->DrawCCMessageBox(Profile::Dialogue::Get().ADVBoxSprite,
                                 Profile::CC::DialogueBox::Get().ADVBoxMask,
                                 Profile::Dialogue::Get().ADVBoxPos,
                                 glm::vec4(1.0f), (int)(tint.a * 272.0f), 16,
                                 TextBoxEffect.Progress);

      NametagDisplayInst->Render(nameInfo, tint);
    } break;

    case DPM_NVL: {
      glm::vec4 nvlBoxTint(0.0f, 0.0f, 0.0f,
                           tint.a * Profile::Dialogue::Get().NVLBoxMaxOpacity);
      Renderer->DrawQuad(RectF(0, 0, Profile::Game::Get().DesignWidth,
                               Profile::Game::Get().DesignHeight),
                         nvlBoxTint);
    } break;

    default:
      ImpLogSlow(LogLevel::Error, LogChannel::General,
                 "Unexpected dialogue page mode {:d} in Chaos;Child textbox",
                 static_cast<int>(mode));
      break;
  }
}

}  // namespace CC
}  // namespace Impacto