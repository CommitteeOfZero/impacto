#include "sysmesbox.h"

#include "../../profile/ui/sysmesbox.h"
#include "../../profile/games/mo6tw/sysmesbox.h"
#include "../../profile/dialogue.h"
#include "../../profile/scriptvars.h"
#include "../../mem.h"
#include "../../renderer/renderer.h"

namespace Impacto {
namespace UI {
namespace MO6TW {

using namespace Impacto::UI::Widgets;
using namespace Impacto::Profile::ScriptVars;
using namespace Impacto::Profile::SysMesBox;
using namespace Impacto::Profile::MO6TW::SysMesBox;

void SysMesBox::AddMessageItems() {
  float diff = 0.0f;
  float maxWidth = FLT_MIN;
  for (int i = 0; i < MessageCount; i++) {
    if (maxWidth < MessageWidths[i]) maxWidth = MessageWidths[i];
  }
  if (maxWidth < BoxMinimumWidth) maxWidth = BoxMinimumWidth;

  for (int i = 0; i < MessageCount; i++) {
    if (Messages[i].empty()) continue;

    diff = Messages[i][0].Position.x - (TextX - (maxWidth / 2.0f));
    for (ProcessedTextGlyph& glyph : Messages[i]) {
      glyph.MoveTo(
          {glyph.Position.x - diff, TextMiddleY + (i * TextLineHeight)});
    }

    Label* message =
        new Label(Messages[i],
                  {TextX - maxWidth / 2.0f, TextMiddleY + i * TextLineHeight},
                  RendererOutlineMode::Full);

    MessageItems->Add(message, FDIR_DOWN);
  }
}

void SysMesBox::AddChoiceItems() {
  const Sprite nullSprite;
  const auto onClick = [this](auto* btn) { return ChoiceItemOnClick(btn); };

  float maxWidth = FLT_MIN;
  for (int i = 0; i < MessageCount; i++) {
    if (maxWidth < MessageWidths[i]) maxWidth = MessageWidths[i];
  }
  if (maxWidth < BoxMinimumWidth) maxWidth = BoxMinimumWidth;

  float totalChoiceWidth = 0.0f;
  for (int i = 0; i < ChoiceCount; i++) {
    totalChoiceWidth += ChoiceWidths[i] + ChoicePadding;
  }
  if (maxWidth < totalChoiceWidth) maxWidth = totalChoiceWidth;
  if (maxWidth < MinMaxMesWidth) maxWidth = MinMaxMesWidth;

  ChoiceX = (maxWidth / 2.0f) - totalChoiceWidth + ChoiceXBase;

  float tempChoiceX = ChoiceX;

  for (int i = 0; i < ChoiceCount; i++) {
    float diff = Choices[i][0].Position.x - tempChoiceX;
    for (ProcessedTextGlyph& glyph : Choices[i]) {
      glyph.MoveTo({glyph.Position.x - diff, ChoiceY});
    }

    Button* choice = new Button(
        i, nullSprite, nullSprite, SelectionHighlight,
        glm::vec2(Choices[i][0].DestRect.X, Choices[i][0].DestRect.Y));

    choice->SetText(Choices[i], ChoiceWidths[i],
                    Profile::Dialogue::DefaultFontSize,
                    RendererOutlineMode::Full);
    choice->OnClickHandler = onClick;

    ChoiceItems->Add(choice, FDIR_LEFT);

    tempChoiceX += ChoiceWidths[i] + ChoicePadding;
  }
}

void SysMesBox::Render() {
  if (State == Hidden) return;

  glm::vec4 col(1.0f, 1.0f, 1.0f, FadeAnimation.Progress);

  float maxWidth = FLT_MIN;
  for (int i = 0; i < MessageCount; i++) {
    if (maxWidth < MessageWidths[i]) maxWidth = MessageWidths[i];
  }
  if (maxWidth < BoxMinimumWidth) maxWidth = BoxMinimumWidth;

  Renderer->DrawSprite(BoxPartLeft, glm::vec2(BoxX - (maxWidth / 2.0f), BoxY),
                       col);

  float remainWidth = maxWidth - BoxMiddleRemainBase;
  float currentX = BoxMiddleBaseX - (maxWidth / 2.0f);
  while (remainWidth >= BoxMiddleBaseWidth) {
    Renderer->DrawSprite(BoxPartMiddle, glm::vec2(currentX, BoxY), col);
    currentX += BoxMiddleBaseWidth;
    remainWidth -= BoxMiddleBaseWidth;
  }

  BoxPartRight.Bounds.X = BoxRightBaseX - (remainWidth + BoxRightRemainPad);
  BoxPartRight.Bounds.Width = (remainWidth + BoxRightRemainPad) - 1.0f;
  Renderer->DrawSprite(BoxPartRight, glm::vec2(currentX, BoxY), col);

  MessageItems->Tint.a = FadeAnimation.Progress;
  MessageItems->Render();
  ChoiceItems->Tint.a = FadeAnimation.Progress;
  ChoiceItems->Render();
}

}  // namespace MO6TW
}  // namespace UI
}  // namespace Impacto