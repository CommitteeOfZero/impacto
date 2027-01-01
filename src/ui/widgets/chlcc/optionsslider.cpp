#include "optionsslider.h"

#include "../../../profile/games/chlcc/optionsmenu.h"
#include "../../../renderer/renderer.h"
#include "../../../inputsystem.h"
#include "../../../vm/interface/input.h"

namespace Impacto {
namespace UI {
namespace Widgets {
namespace CHLCC {

using namespace Impacto::Vm::Interface;

void OptionsSlider::OnMutedClick(ClickArea const* clickArea) {
  if (*Slider.Value == Slider.StartValue) {
    *Slider.Value = BeforeMutedProgress;
  } else {
    BeforeMutedProgress = *Slider.Value;
    *Slider.Value = Slider.StartValue;
  }

  OldProgress = *Slider.Value;
  Changing = false;
};

OptionsSlider::OptionsSlider(float& value, const float min, const float max,
                             const Sprite bar, const Sprite fill,
                             const glm::vec2 topRight, const RectF hoverBounds,
                             const std::function<void(OptionsEntry*)> highlight,
                             const std::optional<Sprite> mutedSprite)
    : OptionsEntry(hoverBounds, highlight),
      OldProgress(value),
      Slider(0,
             topRight +
                 Profile::CHLCC::OptionsMenu::Get().SliderBarTopRightOffset +
                 Profile::CHLCC::OptionsMenu::Get().SliderBarFillOffset -
                 glm::vec2(bar.ScaledWidth(), 0.0f),
             min, max, &value, ScrollbarDirection::SBDIR_HORIZONTAL,
             fill.Bounds.GetSize()),
      BarSprite(bar),
      MutedSprite(mutedSprite),
      BeforeMutedProgress(min) {
  Slider.FillSprite = fill;

  ChangingFadeAnimation.SetDuration(
      Profile::CHLCC::OptionsMenu::Get().SliderBarFadeDuration);
  ChangingFadeAnimation.LoopMode = AnimationLoopMode::ReverseDirection;
  ChangingFadeAnimation.StartIn();

  if (MutedSprite.has_value()) {
    const glm::vec2 clickAreaPos =
        Bounds.GetPos() + Profile::CHLCC::OptionsMenu::Get().VoiceMutedOffset;
    const RectF clickRect(clickAreaPos.x, clickAreaPos.y,
                          MutedSprite->ScaledWidth(),
                          MutedSprite->ScaledHeight());

    MuteClickArea = ClickArea(0, clickRect, [this](auto const* clickArea) {
      OnMutedClick(clickArea);
    });
  }
}

void OptionsSlider::Render() {
  Renderer->DrawSprite(
      BarSprite, Slider.GetTrackBounds().GetPos() -
                     Profile::CHLCC::OptionsMenu::Get().SliderBarFillOffset);

  const float fillAlpha =
      Changing ? 0.5f + ChangingFadeAnimation.Progress * 0.5f : 1.0f;
  Slider.Tint.a = fillAlpha;
  Slider.Render();

  if (MutedSprite.has_value() && *Slider.Value <= Slider.StartValue) {
    const float mutedAlpha =
        (Changing && OldProgress > Slider.StartValue) ? fillAlpha : 1.0f;

    Renderer->DrawSprite(
        *MutedSprite,
        Bounds.GetPos() + Profile::CHLCC::OptionsMenu::Get().VoiceMutedOffset,
        {1.0f, 1.0f, 1.0f, mutedAlpha});
  }
}

void OptionsSlider::Update(float dt) {
  OptionsEntry::Update(dt);

  if (!HasFocus && Changing) {
    *Slider.Value = OldProgress;
    Changing = false;
  }

  ChangingFadeAnimation.Update(dt);
  Slider.Update(dt);
  if (MuteClickArea) MuteClickArea->Update(dt);
}

void OptionsSlider::UpdateInput(float dt) {
  const bool slidingByMouse =
      Slider.GetTrackBounds().ContainsPoint(Input::InitMousePos) &&
      (Input::MouseButtonIsDown[SDL_BUTTON_LEFT] || Input::TouchHeldDown);

  OptionsEntry::UpdateInput(dt);

  Slider.HasFocus = HasFocus;
  if (Input::CurrentInputDevice != Input::Device::Touch || slidingByMouse)
    Slider.UpdateInput(dt);
  Slider.ClampValue();

  Changing |= *Slider.Value != OldProgress;

  if (MuteClickArea) {
    MuteClickArea->UpdateInput(dt);
    if (HasFocus && !Changing && PADinputButtonWentDown & PAD1A)
      OnMutedClick(&(*MuteClickArea));
  }

  if (Changing && (PADinputButtonWentDown & PAD1A || slidingByMouse)) {
    UpdateValue();
  }
}

void OptionsSlider::UpdateValue() {
  OldProgress = *Slider.Value;
  Changing = false;
}

void OptionsSlider::Show() {
  OptionsEntry::Show();
  Slider.Show();
  if (MuteClickArea) MuteClickArea->Show();

  OldProgress = *Slider.Value;
}

void OptionsSlider::Hide() {
  Changing = false;
  *Slider.Value = OldProgress;

  Slider.Hide();
  if (MuteClickArea) MuteClickArea->Hide();
  OptionsEntry::Hide();
}

void OptionsSlider::Move(glm::vec2 relativePos) {
  OptionsEntry::Move(relativePos);
  Slider.Move(relativePos);
  if (MuteClickArea) MuteClickArea->Move(relativePos);
}

}  // namespace CHLCC
}  // namespace Widgets
}  // namespace UI
}  // namespace Impacto
