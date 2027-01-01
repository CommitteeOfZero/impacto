#include "sysmesbox.h"

#include "../../profile/ui/sysmesbox.h"
#include "../../profile/games/darling/sysmesbox.h"
#include "../../profile/dialogue.h"
#include "../../profile/scriptvars.h"
#include "../../mem.h"
#include "../../renderer/renderer.h"

namespace Impacto {
namespace UI {
namespace Darling {

using namespace Impacto::UI::Widgets;
using namespace Impacto::Profile::ScriptVars;
using namespace Impacto::Profile::Darling::SysMesBox;

void SysMesBox::AddMessageItems() {
  const TextModeInfo& textModeInfo = GetTextModeInfo();
  const float lineHeight =
      textModeInfo.LineSpacing + textModeInfo.TextGlyphSize.y;

  const float maxWidth =
      Messages.empty()
          ? BoxMinimumWidth
          : std::max(
                BoxMinimumWidth,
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

  float maxWidth =
      Messages.empty()
          ? BoxMinimumWidth
          : std::max(
                BoxMinimumWidth,
                std::ranges::max(Messages, std::less<float>(),
                                 [](const auto& el) { return el.Bounds.Width; })
                    .Bounds.Width);

  const float totalChoiceWidth = std::accumulate(
      Choices.begin(), Choices.end(), ChoicePadding * Choices.size(),
      [](const float lhs, const TextPage& rhs) {
        return lhs + rhs.Bounds.Width;
      });
  maxWidth = std::max(maxWidth, std::max(totalChoiceWidth, MinMaxMesWidth));

  ChoiceX = (maxWidth / 2.0f) - totalChoiceWidth + ChoiceXBase;

  float tempChoiceX = ChoiceX;

  for (size_t i = 0; i < Choices.size(); i++) {
    Choices[i].MoveTo({tempChoiceX, ChoiceY});

    Button* const choice =
        new Button(static_cast<int>(i), nullSprite, nullSprite,
                   SelectionHighlight, Choices[i].Bounds.GetPos());

    choice->SetText(Choices[i].Glyphs, Choices[i].Bounds.Width,
                    Profile::Dialogue::Get().DefaultFontSize,
                    RendererOutlineMode::Full);
    choice->OnClickHandler = onClick;

    ChoiceItems->Add(choice, FDIR_LEFT);

    tempChoiceX += Choices[i].Bounds.Width + ChoicePadding;
  }
}

void SysMesBox::Render() {
  if (State == Hidden) return;

  const glm::vec4 col(1.0f, 1.0f, 1.0f, FadeAnimation.Progress);

  const float maxWidth =
      Messages.empty()
          ? BoxMinimumWidth
          : std::max(
                BoxMinimumWidth,
                std::ranges::max(Messages, std::less<float>(),
                                 [](const auto& el) { return el.Bounds.Width; })
                    .Bounds.Width);

  const float leftStartX = BoxMiddleBaseX - (maxWidth / 2.0f);
  Renderer->DrawSprite(BoxPartLeft, glm::vec2(leftStartX, BoxY), col);

  BoxPartMiddle.BaseScale =
      glm::vec2((maxWidth - BoxRightBaseWidth) / BoxMiddleBaseWidth, 1.0f);
  Renderer->DrawSprite(BoxPartMiddle,
                       glm::vec2(leftStartX + BoxRightRemainPad, BoxY), col);

  Renderer->DrawSprite(
      BoxPartRight, glm::vec2(leftStartX + maxWidth + BoxRightBaseWidth, BoxY),
      col);

  MessageItems->Tint.a = FadeAnimation.Progress;
  MessageItems->Render();
  ChoiceItems->Tint.a = FadeAnimation.Progress;
  ChoiceItems->Render();
}

}  // namespace Darling
}  // namespace UI
}  // namespace Impacto