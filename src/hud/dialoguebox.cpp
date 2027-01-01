#include "dialoguebox.h"

#include "mo6tw/dialoguebox.h"
#include "chlcc/dialoguebox.h"
#include "cc/dialoguebox.h"

#include "../text/dialoguepage.h"
#include "../renderer/renderer.h"
#include "../profile/dialogue.h"
#include "../profile/game.h"
#include "../mem.h"
#include "../log.h"
#include "../profile/scriptvars.h"
#include "../profile/vm.h"
#include "../vm/vm.h"
#include "../character2d.h"

namespace Impacto {

using namespace Impacto::Profile::ScriptVars;

std::unique_ptr<DialogueBox> DialogueBox::Create(const DialoguePage& page) {
  switch (Profile::Dialogue::Get().DialogueBoxCurrentType) {
    default:
      ImpLog(LogLevel::Warning, LogChannel::General,
             "Attempting to create unexpected DialogueBox type {:d}; "
             "defaulting to Void",
             static_cast<int>(Profile::Dialogue::Get().DialogueBoxCurrentType));
      [[fallthrough]];
    case DialogueBoxType::None:
      return std::make_unique<VoidDialogueBox>(page);

    case DialogueBoxType::MO6TW:
      return std::make_unique<MO6TW::DialogueBox>(page);

    case DialogueBoxType::CHLCC:
      return std::make_unique<CHLCC::DialogueBox>(page);

    case DialogueBoxType::CC:
      return std::make_unique<CC::DialogueBox>(page);

    case DialogueBoxType::Plain:
      return std::make_unique<PlainDialogueBox>(page);
  }
}

glm::vec2 DialogueBox::GetScrWorkPos() const {
  using namespace Impacto::Profile::ScriptVars;
  const int offset =
      ParentPage.get().Id * Profile::Vm::Get().ScrWorkMesStructSize;
  return {ScrWork[SW_MESWIN0POSX + offset], ScrWork[SW_MESWIN0POSY + offset]};
}

PlainDialogueBox::PlainDialogueBox(const DialoguePage& page)
    : DialogueBox(page) {
  using namespace UI::Widgets;

  Sprite nullSprite = Sprite();
  nullSprite.Bounds = RectF(0.0f, 0.0f, 0.0f, 0.0f);

  const auto& dialogue = Profile::Dialogue::Get();
  if (dialogue.HasAutoButton) {
    ControlButtons.emplace_back(std::make_unique<Button>(
        0, dialogue.AutoButtonSprite, dialogue.AutoButtonSprite, nullSprite,
        dialogue.AutoButtonPosition));
  }

  if (dialogue.HasSkipButton) {
    ControlButtons.emplace_back(std::make_unique<Button>(
        0, dialogue.SkipButtonSprite, dialogue.SkipButtonSprite, nullSprite,
        dialogue.SkipButtonPosition));
  }

  if (dialogue.HasBacklogButton) {
    ControlButtons.emplace_back(std::make_unique<Button>(
        0, dialogue.BacklogButtonSprite, dialogue.BacklogButtonSprite,
        nullSprite, dialogue.BacklogButtonPosition));
  }

  if (dialogue.HasMenuButton) {
    ControlButtons.emplace_back(std::make_unique<Button>(
        0, dialogue.MenuButtonSprite, dialogue.MenuButtonSprite, nullSprite,
        dialogue.MenuButtonPosition));
  }
}

void PlainDialogueBox::Show() {
  DialogueBox::Show();
  VisibilityState = Shown;
}

void PlainDialogueBox::Hide() {
  DialogueBox::Hide();
  VisibilityState = Hidden;
}

void PlainDialogueBox::UpdateInput(float dt) {
  DialogueBox::UpdateInput(dt);
  UpdateControlButtons(dt);
}

void PlainDialogueBox::Render(const DialoguePageMode mode,
                              const NameInfo& nameInfo, glm::vec4 tint) {
  tint = glm::vec4(glm::vec3(ScrWorkGetColor(SW_MESWINDOW_COLOR)), tint.a);

  const auto& dialogue = Profile::Dialogue::Get();
  if (mode == DPM_ADV) {
    Renderer->DrawSprite(dialogue.ADVBoxSprite, dialogue.ADVBoxPos, tint);
    RenderControlButtons(tint);

    if (!nameInfo.Name.empty()) {
      if (dialogue.HasSpeakerPortraits) {
        // Draw Face
        for (int i = 0; i < std::ssize(SpeakerPortraits); i++) {
          int bufId = ScrWork[SW_FACE1SURF + i];
          SpeakerPortraits[bufId].UpdateState(i);

          SpeakerPortraits[bufId].Tint = tint;
          SpeakerPortraits[bufId].Position +=
              glm::vec2(dialogue.SpeakerPortraitBaseOffsetX,
                        dialogue.SpeakerPortraitBaseOffsetY);

          SpeakerPortraits[bufId].Render(-1);
        }
      }
    }

    NametagDisplayInst->Render(nameInfo, tint);

  } else {
    assert(mode == DPM_REV);

    glm::vec4 nvlBoxTint(0.0f, 0.0f, 0.0f, tint.a * dialogue.NVLBoxMaxOpacity);
    Renderer->DrawQuad(RectF(0, 0, Profile::Game::Get().DesignWidth,
                             Profile::Game::Get().DesignHeight),
                       nvlBoxTint);
  }
}

void PlainDialogueBox::UpdateControlButtons(float dt) {
  for (auto& button : ControlButtons) {
    button->UpdateInput(dt);
    button->Update(dt);
  }
}

void PlainDialogueBox::RenderControlButtons(glm::vec4 col) {
  for (auto& button : ControlButtons) {
    button->Tint = col;
    button->Render();
  }
}

void VoidDialogueBox::Show() {
  DialogueBox::Show();
  VisibilityState = Shown;
}

void VoidDialogueBox::Hide() {
  DialogueBox::Hide();
  VisibilityState = Hidden;
}

}  // namespace Impacto