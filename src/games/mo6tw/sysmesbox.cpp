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

void SysMesBox::AddMessageItems() {
  const TextModeInfo& textModeInfo = GetTextModeInfo();
  const float lineHeight =
      textModeInfo.LineSpacing + textModeInfo.TextGlyphSize.y;

  const float maxWidth =
      Messages.empty()
          ? Profile::MO6TW::SysMesBox::Get().BoxMinimumWidth
          : std::max(
                Profile::MO6TW::SysMesBox::Get().BoxMinimumWidth,
                std::ranges::max(Messages, std::less<float>(),
                                 [](const auto& el) { return el.Bounds.Width; })
                    .Bounds.Width);

  for (size_t i = 0; i < Messages.size(); i++) {
    if (Messages[i].Glyphs.empty()) continue;

    const auto& sysMesBox = Profile::SysMesBox::Get();
    Messages[i].MoveTo({sysMesBox.TextX - maxWidth / 2.0f,
                        sysMesBox.TextMiddleY + i * lineHeight});

    Label* const message = new Label(Messages[i].Glyphs,
                                     {sysMesBox.TextX - maxWidth / 2.0f,
                                      sysMesBox.TextMiddleY + i * lineHeight},
                                     RendererOutlineMode::Full);

    MessageItems->Add(message, FDIR_DOWN);
  }
}

void SysMesBox::AddChoiceItems() {
  const Sprite nullSprite;
  const auto onClick = [this](auto* btn) { return ChoiceItemOnClick(btn); };

  const auto& sysMesBox = Profile::MO6TW::SysMesBox::Get();
  float maxWidth =
      Messages.empty()
          ? sysMesBox.BoxMinimumWidth
          : std::max(
                sysMesBox.BoxMinimumWidth,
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

    Button* const choice =
        new Button(static_cast<int>(i), nullSprite, nullSprite,
                   sysMesBox.SelectionHighlight, Choices[i].Bounds.GetPos());

    choice->SetText(Choices[i].Glyphs, Choices[i].Bounds.Width,
                    Profile::Dialogue::Get().DefaultFontSize,
                    RendererOutlineMode::Full);
    choice->OnClickHandler = onClick;

    ChoiceItems->Add(choice, FDIR_LEFT);

    tempChoiceX += Choices[i].Bounds.Width + sysMesBox.ChoicePadding;
  }
}

void SysMesBox::Render() {
  if (State == Hidden) return;

  const glm::vec4 col(1.0f, 1.0f, 1.0f, FadeAnimation.Progress);

  const auto& sysMesBox = Profile::MO6TW::SysMesBox::Get();
  const float maxWidth =
      Messages.empty()
          ? sysMesBox.BoxMinimumWidth
          : std::max(
                sysMesBox.BoxMinimumWidth,
                std::ranges::max(Messages, std::less<float>(),
                                 [](const auto& el) { return el.Bounds.Width; })
                    .Bounds.Width);

  Renderer->DrawSprite(
      sysMesBox.BoxPartLeft,
      glm::vec2(sysMesBox.BoxX - (maxWidth / 2.0f), sysMesBox.BoxY), col);

  float remainWidth = maxWidth - sysMesBox.BoxMiddleRemainBase;
  float currentX = sysMesBox.BoxMiddleBaseX - (maxWidth / 2.0f);
  while (remainWidth >= sysMesBox.BoxMiddleBaseWidth) {
    Renderer->DrawSprite(sysMesBox.BoxPartMiddle,
                         glm::vec2(currentX, sysMesBox.BoxY), col);
    currentX += sysMesBox.BoxMiddleBaseWidth;
    remainWidth -= sysMesBox.BoxMiddleBaseWidth;
  }

  Sprite boxPartRight = sysMesBox.BoxPartRight;
  boxPartRight.Bounds.X =
      sysMesBox.BoxRightBaseX - (remainWidth + sysMesBox.BoxRightRemainPad);
  boxPartRight.Bounds.Width =
      (remainWidth + sysMesBox.BoxRightRemainPad) - 1.0f;
  Renderer->DrawSprite(boxPartRight, glm::vec2(currentX, sysMesBox.BoxY), col);

  MessageItems->Tint.a = FadeAnimation.Progress;
  MessageItems->Render();
  ChoiceItems->Tint.a = FadeAnimation.Progress;
  ChoiceItems->Render();
}

}  // namespace MO6TW
}  // namespace UI
}  // namespace Impacto