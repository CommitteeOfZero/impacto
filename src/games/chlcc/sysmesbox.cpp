#include "sysmesbox.h"

#include "../../profile/ui/sysmesbox.h"
#include "../../profile/games/chlcc/sysmesbox.h"
#include "../../profile/dialogue.h"
#include "../../profile/vm.h"
#include "../../profile/scriptvars.h"
#include "../../mem.h"
#include "../../renderer/renderer.h"
#include "../../util.h"
#include "../../ui/widgets/chlcc/systemmessagebutton.h"

namespace Impacto {
namespace UI {
namespace CHLCC {

using namespace Impacto::UI::Widgets;
using namespace Impacto::Profile::ScriptVars;
using namespace Impacto::Profile::SysMesBox;
using namespace Impacto::Profile::CHLCC::SysMesBox;
using namespace Impacto::UI::Widgets::CHLCC;

SysMesBox::SysMesBox() {
  LoadingStarsFadeAnimation.DurationIn = LoadingStarsFadeDuration;
}

void SysMesBox::AddMessageItems() {
  float maxWidth = MinHighlightWidth;
  for (int i = 0; i < MessageCount; i++) {
    maxWidth = std::max(maxWidth, MessageWidths[i]);
  }

  for (int i = 0; i < MessageCount; i++) {
    if (Messages[i].empty()) continue;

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

  float maxWidth = MinHighlightWidth;
  for (int i = 0; i < MessageCount; i++) {
    maxWidth = std::max(maxWidth, MessageWidths[i]);
  }

  float totalChoiceWidth = 0.0f;
  for (int i = 0; i < ChoiceCount; i++) {
    totalChoiceWidth += ChoiceWidths[i] + ChoicePadding;
  }
  maxWidth = std::max(maxWidth, totalChoiceWidth);
  maxWidth = std::max(maxWidth, MinMaxMesWidth);

  ChoiceX = (maxWidth / 2.0f) - totalChoiceWidth + ChoiceXBase;

  float tempChoiceX = ChoiceX;

  float diff = 0.0f;
  for (int i = 0; i < ChoiceCount; i++) {
    diff = Choices[i][0].Position.x - tempChoiceX;
    for (ProcessedTextGlyph& choice : Choices[i]) {
      choice.MoveTo({choice.Position.x - diff, ChoiceY});
    }

    Button* choice = new SystemMessageButton(
        i, nullSprite, nullSprite, SelectionLeftPart, SelectionMiddlePart,
        SelectionRightPart,
        glm::vec2(Choices[i][0].DestRect.X, Choices[i][0].DestRect.Y));
    choice->HighlightOffset = glm::vec2(HighlightXOffset, HighlightYOffset);

    choice->SetText(Choices[i], ChoiceWidths[i],
                    Profile::Dialogue::DefaultFontSize,
                    RendererOutlineMode::Full);
    choice->OnClickHandler = onClick;

    ChoiceItems->Add(choice, FDIR_LEFT);

    tempChoiceX += ChoiceWidths[i] + ChoicePadding;
  }
}

void SysMesBox::Show() {
  UI::SysMesBox::Show();

  LoadingStarsFadeAnimation.StartIn(true);
  for (SysMesBoxStar& star : LoadingStars) {
    star.Angle = ScrWorkAngleToRad(CALCrnd(8192) << 3);
    star.RotationSpeed = ScrWorkAngleToRad(CALCrnd(4096) - 2048);
  }
}

void SysMesBox::Update(float dt) {
  UI::SysMesBox::Update(dt);

  if (State != Hidden && GetFlag(SF_SAVEICON)) {
    LoadingStarsFadeAnimation.Update(dt);
    for (SysMesBoxStar& star : LoadingStars) {
      star.Angle += star.RotationSpeed;
    }
  }
}

void SysMesBox::Render() {
  if (State == Hidden) return;

  glm::vec4 col(1.0f, 1.0f, 1.0f, FadeAnimation.Progress);

  float maxWidth = FLT_MIN;
  for (int i = 0; i < MessageCount; i++) {
    if (maxWidth < MessageWidths[i]) maxWidth = MessageWidths[i];
  }
  if (maxWidth < MinMaxMesWidth) maxWidth = MinMaxMesWidth;

  Renderer->DrawSprite(Box, glm::vec2(BoxX, BoxY), col);

  MessageItems->Tint.a = FadeAnimation.Progress;
  MessageItems->Render();
  ChoiceItems->Tint.a = FadeAnimation.Progress;
  ChoiceItems->Render();

  if (GetFlag(SF_SAVEICON)) {
    for (size_t i = 0; i < LoadingStars.size(); i++) {
      const SysMesBoxStar& star = LoadingStars[i];
      glm::vec2 position =
          LoadingStarsPosition + glm::vec2(LoadingStar.ScaledWidth() * i, 0.0f);

      CornersQuad dest = LoadingStar.ScaledBounds()
                             .RotateAroundCenter(star.Angle)
                             .Translate(position);

      float alpha = LoadingStarsFadeAnimation.Progress;
      Renderer->DrawSprite(LoadingStar, dest, {1.0f, 1.0f, 1.0f, alpha});
    }
  }
}

}  // namespace CHLCC
}  // namespace UI
}  // namespace Impacto
