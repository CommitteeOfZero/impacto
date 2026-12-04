#include "sysmesbox.h"

#include "../../profile/ui/sysmesbox.h"
#include "../../profile/games/cc/sysmesbox.h"
#include "../../profile/dialogue.h"
#include "../../profile/game.h"
#include "../../profile/vm.h"
#include "../../profile/scriptvars.h"
#include "../../mem.h"
#include "../../renderer/renderer.h"
#include "../../vm/interface/input.h"
#include "../../audio/audiosystem.h"

namespace Impacto {
namespace UI {
namespace CC {

using namespace Impacto::UI::Widgets;
using namespace Impacto::Profile::ScriptVars;
using namespace Impacto::Profile::SysMesBox;
using namespace Impacto::Profile::CC::SysMesBox;
using namespace Impacto::Vm::Interface;

void SysMesBox::ChoiceItemOnClick(Button* target) {
  UI::SysMesBox::ChoiceItemOnClick(target);
  Audio::PlayInGroup(Audio::ACG_SE, "sysse", 2, false, 0);
}

void SysMesBox::AddMessageItems() {
  const TextModeInfo& textModeInfo = GetTextModeInfo();
  const float lineHeight =
      textModeInfo.LineSpacing + textModeInfo.TextGlyphSize.y;

  const float textBeginY = (TextMiddleY - lineHeight * Messages.size()) / 2.0f;
  const float maxWidth =
      Messages.empty()
          ? 0.0f
          : std::ranges::max(Messages, std::less<float>(), [](const auto& el) {
              return el.Bounds.Width;
            }).Bounds.Width;

  for (size_t i = 0; i < Messages.size(); i++) {
    if (Messages[i].Glyphs.empty()) continue;

    Label* const message =
        new Label(Messages[i].Glyphs,
                  {(TextX - maxWidth) / 2.0f, textBeginY + lineHeight * i},
                  RendererOutlineMode::Full);

    MessageItems->Add(message, FDIR_DOWN);
  }
}

void SysMesBox::AddChoiceItems() {
  const Sprite nullSprite;
  const auto onClick = [this](auto* btn) { return ChoiceItemOnClick(btn); };

  if (Choices.size() == 1) {
    WidgetOK =
        new Button(0, ButtonOK, ButtonOKHighlighted, nullSprite,
                   glm::vec2(ButtonOKCenterPosX - (ButtonOK.Bounds.Width / 2),
                             ButtonOKCenterPosY - (ButtonOK.Bounds.Height / 2)),
                   ButtonOkHoverBounds);
    WidgetOK->OnClickHandler = onClick;
    ChoiceItems->Add(WidgetOK, FDIR_RIGHT);

  } else if (Choices.size() == 2) {
    WidgetYes = new Button(
        0, ButtonYes, ButtonYesHighlighted, nullSprite,
        glm::vec2(ButtonYesCenterPosX - (ButtonYes.Bounds.Width / 2),
                  ButtonYesCenterPosY - (ButtonYes.Bounds.Height / 2)),
        ButtonYesHoverBounds);
    WidgetYes->OnClickHandler = onClick;
    ChoiceItems->Add(WidgetYes, FDIR_RIGHT);
    WidgetNo =
        new Button(1, ButtonNo, ButtonNoHighlighted, nullSprite,
                   glm::vec2(ButtonNoCenterPosX - (ButtonNo.Bounds.Width / 2),
                             ButtonNoCenterPosY - (ButtonNo.Bounds.Height / 2)),
                   ButtonNoHoverBounds);
    WidgetNo->OnClickHandler = onClick;
    ChoiceItems->Add(WidgetNo, FDIR_LEFT);
  }
}

void SysMesBox::UpdateInput(float dt) {
  if (!IsFocused) return;

  const auto* const prevSelected = CurrentlyFocusedElement;
  UI::SysMesBox::UpdateInput(dt);
  if (CurrentlyFocusedElement && prevSelected != CurrentlyFocusedElement) {
    Audio::PlayInGroup(Audio::ACG_SE, "sysse", 1, false, 0.0f);
  }
}

void SysMesBox::Update(float dt) {
  UI::SysMesBox::Update(dt);

  if (State == Hiding) {
    BoxAnimCount = FadeAnimation.Progress * ScrWork[SW_SYSMESANIMCTF];
    if (BoxAnimCount <= 0.0f) {
      BoxAnimCount = 0.0f;
    }
  } else if (State == Showing) {
    BoxAnimCount = FadeAnimation.Progress * ScrWork[SW_SYSMESANIMCTF];
    if (BoxAnimCount >= ScrWork[SW_SYSMESANIMCTF]) {
      BoxAnimCount = static_cast<float>(ScrWork[SW_SYSMESANIMCTF]);
    }
  }

  ScrWork[SW_SYSMESANIMCTCUR] = static_cast<int>(BoxAnimCount);

  const float animationProgress = FadeAnimation.Progress * AnimationSpeed;

  if (animationProgress > SealSpriteCount) {
    if (Choices.size() == 2) {
      float offsetProgress =
          std::min(animationProgress - AnimationProgressWidgetsStartOffset,
                   ButtonYesAnimationProgressEnd);
      float scaleYes =
          ButtonScaleMax - (offsetProgress * ButtonYesNoScaleMultiplier);
      WidgetYes->NormalSprite.BaseScale = glm::vec2(scaleYes);
      WidgetYes->FocusedSprite.BaseScale = glm::vec2(scaleYes);
      WidgetYes->MoveTo(glm::vec2(
          ButtonYesCenterPosX - (WidgetYes->NormalSprite.ScaledWidth() * 0.5f),
          ButtonYesCenterPosY -
              (WidgetYes->NormalSprite.ScaledHeight() * 0.5f)));
      WidgetYes->Tint =
          glm::vec4(1.0f, 1.0f, 1.0f, offsetProgress / ButtonYesNoAlphaDivider);

      if (animationProgress - AnimationProgressWidgetsStartOffset >
          ButtonNoDisplayStart) {
        offsetProgress = animationProgress - ButtonNoAnimationProgressOffset;
        float scaleNo =
            ButtonScaleMax - (offsetProgress * ButtonYesNoScaleMultiplier);
        WidgetNo->NormalSprite.BaseScale = glm::vec2(scaleNo);
        WidgetNo->FocusedSprite.BaseScale = glm::vec2(scaleNo);
        WidgetNo->MoveTo(glm::vec2(
            ButtonNoCenterPosX - (WidgetNo->NormalSprite.ScaledWidth() * 0.5f),
            ButtonNoCenterPosY -
                (WidgetNo->NormalSprite.ScaledHeight() * 0.5f)));
        WidgetNo->Tint = glm::vec4(1.0f, 1.0f, 1.0f,
                                   offsetProgress / ButtonYesNoAlphaDivider);
      } else {
        WidgetNo->Tint = glm::vec4(1.0f, 1.0f, 1.0f, 0.0f);
      }
    } else if (Choices.size() == 1) {
      float offsetProgress =
          (animationProgress - AnimationProgressWidgetsStartOffset);
      float scaleOk =
          ButtonScaleMax - (offsetProgress * ButtonOKScaleMultiplier);
      WidgetOK->NormalSprite.BaseScale = glm::vec2(scaleOk);
      WidgetOK->FocusedSprite.BaseScale = glm::vec2(scaleOk);
      WidgetOK->MoveTo(glm::vec2(
          ButtonOKCenterPosX - (WidgetOK->NormalSprite.ScaledWidth() * 0.5f),
          ButtonOKCenterPosY - (WidgetOK->NormalSprite.ScaledHeight() * 0.5f)));
      WidgetOK->Tint =
          glm::vec4(1.0f, 1.0f, 1.0f, WidgetsAlphaMultiplier * offsetProgress);
    }
  }
}

void SysMesBox::Render() {
  if (State == Hidden) return;

  const size_t animationFrame =
      static_cast<size_t>(std::ceil(FadeAnimation.Progress * AnimationSpeed));
  const size_t totalSeals = animationFrame > SealSpriteCount
                                ? static_cast<size_t>(SealSpriteCount)
                                : animationFrame;
  for (size_t i = 0; i < totalSeals; i++) {
    const float alpha = glm::clamp(
        0.125f * (FadeAnimation.Progress * AnimationSpeed - i), 0.0f, 1.0f);
    const glm::vec4 col(1.0f, 1.0f, 1.0f, alpha);
    const float scale = (1.0f - alpha) + 1.0f;
    const float width = SumoSealSprites[i].Bounds.Width * scale;
    const float height = SumoSealSprites[i].Bounds.Height * scale;
    Renderer->DrawSprite(
        SumoSealSprites[i],
        RectF(SumoSealCenterPosX[i] - (width * 0.5f),
              SumoSealCenterPosY[i] - (height * 0.5f), width, height),
        col);
  }

  if (animationFrame > SealSpriteCount) {
    MessageItems->Tint.a =
        WidgetsAlphaMultiplier * ((FadeAnimation.Progress * AnimationSpeed) -
                                  AnimationProgressWidgetsStartOffset);
    MessageItems->Render();

    ChoiceItems->Render();
  }
}

}  // namespace CC
}  // namespace UI
}  // namespace Impacto