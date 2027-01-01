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
using namespace Impacto::UI::Widgets::CHLCC;

SysMesBox::SysMesBox() {
  LoadingStarsFadeAnimation.DurationIn =
      Profile::CHLCC::SysMesBox::Get().LoadingStarsFadeDuration;
}

void SysMesBox::AddMessageItems() {
  if (Messages.empty()) return;

  const float maxWidth = std::max(
      Profile::CHLCC::SysMesBox::Get().MinHighlightWidth,
      std::ranges::max(Messages, std::less<float>(), [](const auto& el) {
        return el.Bounds.Width;
      }).Bounds.Width);

  const TextModeInfo& textModeInfo = GetTextModeInfo();
  const float lineHeight =
      textModeInfo.LineSpacing + textModeInfo.TextGlyphSize.y;

  for (size_t i = 0; i < Messages.size(); i++) {
    if (Messages[i].Glyphs.empty()) continue;

    Label* const message =
        new Label(Messages[i].Glyphs,
                  {Profile::SysMesBox::Get().TextX - maxWidth / 2.0f,
                   Profile::SysMesBox::Get().TextMiddleY + i * lineHeight},
                  RendererOutlineMode::Full);

    MessageItems->Add(message, FDIR_DOWN);
  }
}

void SysMesBox::AddChoiceItems() {
  const Sprite nullSprite;
  const auto onClick = [this](auto* btn) { return ChoiceItemOnClick(btn); };

  const auto& sysMesBox = Profile::CHLCC::SysMesBox::Get();
  float maxWidth =
      Messages.empty()
          ? sysMesBox.MinHighlightWidth
          : std::max(
                sysMesBox.MinHighlightWidth,
                std::ranges::max(Messages, std::less<float>(),
                                 [](const auto& el) { return el.Bounds.Width; })
                    .Bounds.Width);

  const float totalChoiceWidth = std::accumulate(
      Choices.begin(), Choices.end(), sysMesBox.ChoicePadding * Choices.size(),
      [](const float lhs, const TextPage& rhs) {
        return lhs + rhs.Bounds.Width;
      });

  maxWidth =
      std::max(maxWidth, std::max(totalChoiceWidth, sysMesBox.MinMaxMesWidth));

  ChoiceX = (maxWidth / 2.0f) - totalChoiceWidth + sysMesBox.ChoiceXBase;

  float tempChoiceX = ChoiceX;

  for (size_t i = 0; i < Choices.size(); i++) {
    Choices[i].MoveTo({tempChoiceX, sysMesBox.ChoiceY});

    Button* choice = new SystemMessageButton(
        static_cast<int>(i), nullSprite, nullSprite,
        sysMesBox.SelectionLeftPart, sysMesBox.SelectionMiddlePart,
        sysMesBox.SelectionRightPart, Choices[i].Bounds.GetPos());
    choice->HighlightOffset =
        glm::vec2(sysMesBox.HighlightXOffset, sysMesBox.HighlightYOffset);

    choice->SetText(Choices[i].Glyphs, Choices[i].Bounds.Width,
                    Profile::Dialogue::Get().DefaultFontSize,
                    RendererOutlineMode::Full);
    choice->OnClickHandler = onClick;

    ChoiceItems->Add(choice, FDIR_LEFT);

    tempChoiceX += Choices[i].Bounds.Width + sysMesBox.ChoicePadding;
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

  const auto& sysMesBox = Profile::CHLCC::SysMesBox::Get();
  Renderer->DrawSprite(sysMesBox.Box, glm::vec2(sysMesBox.BoxX, sysMesBox.BoxY),
                       col);

  MessageItems->Tint.a = FadeAnimation.Progress;
  MessageItems->Render();
  ChoiceItems->Tint.a = FadeAnimation.Progress;
  ChoiceItems->Render();

  if (GetFlag(SF_SAVEICON)) {
    for (size_t i = 0; i < LoadingStars.size(); i++) {
      const SysMesBoxStar& star = LoadingStars[i];
      const glm::vec2 position =
          sysMesBox.LoadingStarsPosition +
          glm::vec2(sysMesBox.LoadingStar.ScaledWidth() * i, 0.0f);

      const CornersQuad dest = sysMesBox.LoadingStar.ScaledBounds()
                                   .RotateAroundCenter(star.Angle)
                                   .Translate(position);

      const float alpha = LoadingStarsFadeAnimation.Progress;
      Renderer->DrawSprite(sysMesBox.LoadingStar, dest,
                           {1.0f, 1.0f, 1.0f, alpha});
    }
  }
}

}  // namespace CHLCC
}  // namespace UI
}  // namespace Impacto
