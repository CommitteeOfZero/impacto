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
using namespace Impacto::Vm::Interface;

void SysMesBox::ChoiceItemOnClick(Button* target) {
  UI::SysMesBox::ChoiceItemOnClick(target);
  Audio::PlayInGroup(Audio::ACG_SE, "sysse", 2, false, 0);
}

void SysMesBox::AddMessageItems() {
  const TextModeInfo& textModeInfo = GetTextModeInfo();
  const float lineHeight =
      textModeInfo.LineSpacing + textModeInfo.TextGlyphSize.y;

  const float textBeginY =
      (Profile::SysMesBox::Get().TextMiddleY - lineHeight * Messages.size()) /
      2.0f;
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
                  {(Profile::SysMesBox::Get().TextX - maxWidth) / 2.0f,
                   textBeginY + lineHeight * i},
                  RendererOutlineMode::Full);

    MessageItems->Add(message, FDIR_DOWN);
  }
}

void SysMesBox::AddChoiceItems() {
  const Sprite nullSprite;
  const auto onClick = [this](auto* btn) { return ChoiceItemOnClick(btn); };

  const auto& sysMesBox = Profile::CC::SysMesBox::Get();
  if (Choices.size() == 1) {
    WidgetOK = new Button(0, sysMesBox.ButtonOK, sysMesBox.ButtonOKHighlighted,
                          nullSprite,
                          glm::vec2(sysMesBox.ButtonOKCenterPosX -
                                        (sysMesBox.ButtonOK.Bounds.Width / 2),
                                    sysMesBox.ButtonOKCenterPosY -
                                        (sysMesBox.ButtonOK.Bounds.Height / 2)),
                          sysMesBox.ButtonOkHoverBounds);
    WidgetOK->OnClickHandler = onClick;
    ChoiceItems->Add(WidgetOK, FDIR_RIGHT);

  } else if (Choices.size() == 2) {
    WidgetYes = new Button(
        0, sysMesBox.ButtonYes, sysMesBox.ButtonYesHighlighted, nullSprite,
        glm::vec2(sysMesBox.ButtonYesCenterPosX -
                      (sysMesBox.ButtonYes.Bounds.Width / 2),
                  sysMesBox.ButtonYesCenterPosY -
                      (sysMesBox.ButtonYes.Bounds.Height / 2)),
        sysMesBox.ButtonYesHoverBounds);
    WidgetYes->OnClickHandler = onClick;
    ChoiceItems->Add(WidgetYes, FDIR_RIGHT);
    WidgetNo = new Button(1, sysMesBox.ButtonNo, sysMesBox.ButtonNoHighlighted,
                          nullSprite,
                          glm::vec2(sysMesBox.ButtonNoCenterPosX -
                                        (sysMesBox.ButtonNo.Bounds.Width / 2),
                                    sysMesBox.ButtonNoCenterPosY -
                                        (sysMesBox.ButtonNo.Bounds.Height / 2)),
                          sysMesBox.ButtonNoHoverBounds);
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

  const float animationProgress =
      FadeAnimation.Progress * Profile::SysMesBox::Get().AnimationSpeed;

  if (animationProgress > Profile::CC::SysMesBox::SealSpriteCount) {
    const auto& sysMesBox = Profile::CC::SysMesBox::Get();
    if (Choices.size() == 2) {
      float offsetProgress = std::min(
          animationProgress - sysMesBox.AnimationProgressWidgetsStartOffset,
          sysMesBox.ButtonYesAnimationProgressEnd);
      float scaleYes = sysMesBox.ButtonScaleMax -
                       (offsetProgress * sysMesBox.ButtonYesNoScaleMultiplier);
      WidgetYes->NormalSprite.BaseScale = glm::vec2(scaleYes);
      WidgetYes->FocusedSprite.BaseScale = glm::vec2(scaleYes);
      WidgetYes->MoveTo(
          glm::vec2(sysMesBox.ButtonYesCenterPosX -
                        (WidgetYes->NormalSprite.ScaledWidth() * 0.5f),
                    sysMesBox.ButtonYesCenterPosY -
                        (WidgetYes->NormalSprite.ScaledHeight() * 0.5f)));
      WidgetYes->Tint = glm::vec4(
          1.0f, 1.0f, 1.0f, offsetProgress / sysMesBox.ButtonYesNoAlphaDivider);

      if (animationProgress - sysMesBox.AnimationProgressWidgetsStartOffset >
          sysMesBox.ButtonNoDisplayStart) {
        offsetProgress =
            animationProgress - sysMesBox.ButtonNoAnimationProgressOffset;
        float scaleNo = sysMesBox.ButtonScaleMax -
                        (offsetProgress * sysMesBox.ButtonYesNoScaleMultiplier);
        WidgetNo->NormalSprite.BaseScale = glm::vec2(scaleNo);
        WidgetNo->FocusedSprite.BaseScale = glm::vec2(scaleNo);
        WidgetNo->MoveTo(
            glm::vec2(sysMesBox.ButtonNoCenterPosX -
                          (WidgetNo->NormalSprite.ScaledWidth() * 0.5f),
                      sysMesBox.ButtonNoCenterPosY -
                          (WidgetNo->NormalSprite.ScaledHeight() * 0.5f)));
        WidgetNo->Tint =
            glm::vec4(1.0f, 1.0f, 1.0f,
                      offsetProgress / sysMesBox.ButtonYesNoAlphaDivider);
      } else {
        WidgetNo->Tint = glm::vec4(1.0f, 1.0f, 1.0f, 0.0f);
      }
    } else if (Choices.size() == 1) {
      float offsetProgress =
          (animationProgress - sysMesBox.AnimationProgressWidgetsStartOffset);
      float scaleOk = sysMesBox.ButtonScaleMax -
                      (offsetProgress * sysMesBox.ButtonOKScaleMultiplier);
      WidgetOK->NormalSprite.BaseScale = glm::vec2(scaleOk);
      WidgetOK->FocusedSprite.BaseScale = glm::vec2(scaleOk);
      WidgetOK->MoveTo(
          glm::vec2(sysMesBox.ButtonOKCenterPosX -
                        (WidgetOK->NormalSprite.ScaledWidth() * 0.5f),
                    sysMesBox.ButtonOKCenterPosY -
                        (WidgetOK->NormalSprite.ScaledHeight() * 0.5f)));
      WidgetOK->Tint = glm::vec4(
          1.0f, 1.0f, 1.0f, sysMesBox.WidgetsAlphaMultiplier * offsetProgress);
    }
  }
}

void SysMesBox::Render() {
  if (State == Hidden) return;

  const size_t animationFrame = static_cast<size_t>(std::ceil(
      FadeAnimation.Progress * Profile::SysMesBox::Get().AnimationSpeed));
  const size_t totalSeals =
      animationFrame > Profile::CC::SysMesBox::SealSpriteCount
          ? static_cast<size_t>(Profile::CC::SysMesBox::SealSpriteCount)
          : animationFrame;
  const auto& sysMesBox = Profile::CC::SysMesBox::Get();
  for (size_t i = 0; i < totalSeals; i++) {
    const float alpha = glm::clamp(
        0.125f *
            (FadeAnimation.Progress * Profile::SysMesBox::Get().AnimationSpeed -
             i),
        0.0f, 1.0f);
    const glm::vec4 col(1.0f, 1.0f, 1.0f, alpha);
    const float scale = (1.0f - alpha) + 1.0f;
    const float width = sysMesBox.SumoSealSprites[i].Bounds.Width * scale;
    const float height = sysMesBox.SumoSealSprites[i].Bounds.Height * scale;
    Renderer->DrawSprite(
        sysMesBox.SumoSealSprites[i],
        RectF(sysMesBox.SumoSealCenterPosX[i] - (width * 0.5f),
              sysMesBox.SumoSealCenterPosY[i] - (height * 0.5f), width, height),
        col);
  }

  if (animationFrame > Profile::CC::SysMesBox::SealSpriteCount) {
    MessageItems->Tint.a =
        sysMesBox.WidgetsAlphaMultiplier *
        ((FadeAnimation.Progress * Profile::SysMesBox::Get().AnimationSpeed) -
         sysMesBox.AnimationProgressWidgetsStartOffset);
    MessageItems->Render();

    ChoiceItems->Render();
  }
}

}  // namespace CC
}  // namespace UI
}  // namespace Impacto