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
  if (Messages.empty()) return;

  const float maxWidth = std::max(
      MinHighlightWidth,
      std::ranges::max(Messages, std::less<float>(), &Item::Width).Width);

  for (size_t i = 0; i < Messages.size(); i++) {
    if (Messages[i].Text.empty()) continue;

    Label* const message =
        new Label(Messages[i].Text,
                  {TextX - maxWidth / 2.0f, TextMiddleY + i * TextLineHeight},
                  RendererOutlineMode::Full);

    MessageItems->Add(message, FDIR_DOWN);
  }
}

void SysMesBox::AddChoiceItems() {
  const Sprite nullSprite;
  const auto onClick = [this](auto* btn) { return ChoiceItemOnClick(btn); };

  float maxWidth = Messages.empty()
                       ? MinHighlightWidth
                       : std::max(MinHighlightWidth,
                                  std::ranges::max(Messages, std::less<float>(),
                                                   &Item::Width)
                                      .Width);

  const float totalChoiceWidth = std::accumulate(
      Choices.begin(), Choices.end(), ChoicePadding * Choices.size(),
      [](const float lhs, const Item& rhs) { return lhs + rhs.Width; });

  maxWidth = std::max(maxWidth, std::max(totalChoiceWidth, MinMaxMesWidth));

  ChoiceX = (maxWidth / 2.0f) - totalChoiceWidth + ChoiceXBase;

  float tempChoiceX = ChoiceX;

  for (size_t i = 0; i < Choices.size(); i++) {
    const float diff = Choices[i].Text.front().Position.x - tempChoiceX;
    for (ProcessedTextGlyph& glyph : Choices[i].Text) {
      glyph.MoveTo({glyph.Position.x - diff, ChoiceY});
    }

    Button* choice = new SystemMessageButton(
        static_cast<int>(i), nullSprite, nullSprite, SelectionLeftPart,
        SelectionMiddlePart, SelectionRightPart,
        glm::vec2(Choices[i].Text.front().DestRect.X,
                  Choices[i].Text.front().DestRect.Y));
    choice->HighlightOffset = glm::vec2(HighlightXOffset, HighlightYOffset);

    choice->SetText(Choices[i].Text, Choices[i].Width,
                    Profile::Dialogue::DefaultFontSize,
                    RendererOutlineMode::Full);
    choice->OnClickHandler = onClick;

    ChoiceItems->Add(choice, FDIR_LEFT);

    tempChoiceX += Choices[i].Width + ChoicePadding;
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

  const glm::vec4 col(1.0f, 1.0f, 1.0f, FadeAnimation.Progress);

  Renderer->DrawSprite(Box, glm::vec2(BoxX, BoxY), col);

  MessageItems->Tint.a = FadeAnimation.Progress;
  MessageItems->Render();
  ChoiceItems->Tint.a = FadeAnimation.Progress;
  ChoiceItems->Render();

  if (GetFlag(SF_SAVEICON)) {
    for (size_t i = 0; i < LoadingStars.size(); i++) {
      const SysMesBoxStar& star = LoadingStars[i];
      const glm::vec2 position =
          LoadingStarsPosition + glm::vec2(LoadingStar.ScaledWidth() * i, 0.0f);

      const CornersQuad dest = LoadingStar.ScaledBounds()
                                   .RotateAroundCenter(star.Angle)
                                   .Translate(position);

      const float alpha = LoadingStarsFadeAnimation.Progress;
      Renderer->DrawSprite(LoadingStar, dest, {1.0f, 1.0f, 1.0f, alpha});
    }
  }
}

}  // namespace CHLCC
}  // namespace UI
}  // namespace Impacto
