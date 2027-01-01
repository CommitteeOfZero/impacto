#include "titlebutton.h"

#include "../../../renderer/renderer.h"
#include "../../../inputsystem.h"
#include "../../../profile/games/cclcc/titlemenu.h"
#include "../../../vm/interface/input.h"
#include "../../../audio/audiosystem.h"

namespace Impacto {
namespace UI {
namespace Widgets {
namespace CCLCC {

TitleButton::TitleButton(int id, Sprite const& norm, Sprite const& focused,
                         Sprite const& highlight, glm::vec2 pos)
    : Widgets::Button(id, norm, focused, highlight, pos) {
  HighlightAnimation.DurationIn =
      Profile::CCLCC::TitleMenu::Get().HighlightAnimationDurationIn;
  HighlightAnimation.DurationOut =
      Profile::CCLCC::TitleMenu::Get().HighlightAnimationDurationOut;
  ChoiceBlinkAnimation.DurationIn =
      Profile::CCLCC::TitleMenu::Get().ChoiceBlinkAnimationDurationIn;
  ChoiceBlinkAnimation.DurationOut = 0;
}

void TitleButton::UpdateInput(float dt) {
  if (Enabled &&
      (IsSubButton || HighlightAnimation.State == AnimationState::Stopped) &&
      ChoiceBlinkAnimation.IsOut()) {
    Button::UpdateInput(dt);
  }
}

void TitleButton::Update(float dt) {
  Widget::Update(dt);
  HighlightAnimation.Update(dt);
  ChoiceBlinkAnimation.Update(dt);
  if (ChoiceBlinkAnimation.IsIn()) {
    ChoiceBlinkAnimation.Progress = 0.0f;
    if (OnClickAnimCompleteHandler) {
      OnClickAnimCompleteHandler(this);
    }
  }
  if (PrevFocusState != HasFocus) {
    PrevFocusState = HasFocus;
    if (Input::CurrentInputDevice != Input::Device::Mouse &&
        ((Vm::Interface::PADinputButtonWentDown |
          Vm::Interface::PADinputButtonRepeatDown |
          Vm::Interface::PADinputButtonRepeatAccelDown) &
         (IsSubButton ? (Vm::Interface::PAD1LEFT | Vm::Interface::PAD1RIGHT)
                      : (Vm::Interface::PAD1UP | Vm::Interface::PAD1DOWN)))) {
      Audio::PlayInGroup(Audio::ACG_SE, "sysse", 1, false, 0);
    }
    if (!IsSubButton) {
      if (HasFocus) {
        if (Input::CurrentInputDevice == Input::Device::Mouse ||
            Input::CurrentInputDevice == Input::Device::Touch) {
          HighlightAnimation.Progress = 1.0f;
        } else if (HighlightAnimation.IsOut()) {
          HighlightAnimation.StartIn();
        }
      } else {
        if (Input::CurrentInputDevice == Input::Device::Mouse ||
            Input::CurrentInputDevice == Input::Device::Touch) {
          HighlightAnimation.Progress = 0.0f;
        } else if (HighlightAnimation.IsIn()) {
          HighlightAnimation.StartOut();
        }
      }
    }
  }
}

void TitleButton::Hide() {
  Button::Hide();
  HighlightAnimation.Progress = 0.0f;
  ChoiceBlinkAnimation.Progress = 0.0f;
  PrevFocusState = false;
}

void TitleButton::Render() {
  // Calculate the blink effect to occur 4 times during the animation
  float blinkProgress = ChoiceBlinkAnimation.Progress * 4.0f;
  float blinkAlpha = 0.5f * (1.0f + cos(blinkProgress * glm::two_pi<float>()));
  glm::vec4 BlinkTint = glm::vec4(1.0f, 1.0f, 1.0f, Tint.a);
  if (ChoiceBlinkAnimation.State == AnimationState::Playing) {
    BlinkTint.a = blinkAlpha;
  }
  if (HasFocus ||
      (!IsSubButton && HighlightAnimation.State == AnimationState::Playing) ||
      ChoiceBlinkAnimation.State == AnimationState::Playing) {
    if (!IsSubButton) {  // Main buttons
      Sprite newHighlightSprite = HighlightSprite;
      float smoothProgress =
          HighlightAnimation.State == AnimationState::Playing
              ? glm::smoothstep(0.0f, 1.0f, HighlightAnimation.Progress)
              : 1.0f;

      newHighlightSprite.Bounds.Width *= smoothProgress;
      Renderer->DrawSprite(
          newHighlightSprite,
          Bounds.GetPos() -
              Profile::CCLCC::TitleMenu::Get().ItemHighlightOffset,
          BlinkTint);
      glm::vec4 pointerTint =
          glm::vec4(1.0f, 1.0f, 1.0f, smoothProgress * blinkAlpha);
      Renderer->DrawSprite(
          Profile::CCLCC::TitleMenu::Get().ItemHighlightPointerSprite,
          glm::vec2(
              Bounds.X - Profile::CCLCC::TitleMenu::Get().ItemHighlightPointerY,
              Bounds.Y),
          pointerTint);
      Renderer->DrawSprite(FocusedSprite, glm::vec2(Bounds.X, Bounds.Y), Tint);
    } else {  // Sub buttons
      Renderer->DrawSprite(HighlightSprite, glm::vec2(Bounds.X, Bounds.Y),
                           BlinkTint);
      Renderer->DrawSprite(FocusedSprite, glm::vec2(Bounds.X, Bounds.Y),
                           BlinkTint);
    }
  } else {
    Renderer->DrawSprite(NormalSprite, glm::vec2(Bounds.X, Bounds.Y), Tint);
  }
}

}  // namespace CCLCC
}  // namespace Widgets
}  // namespace UI
}  // namespace Impacto