#include "tipsnotification.h"

#include "../../profile/hud/tipsnotification.h"
#include "../../profile/games/chlcc/tipsnotification.h"
#include "../../data/tipssystem.h"
#include "../../profile/game.h"

namespace Impacto {
namespace CHLCC {

using namespace Impacto::UI::Widgets;

TipsNotification::TipsNotification() {
  const auto& baseTipsNotification = Profile::TipsNotification::Get();
  const auto& tipsNotification = Profile::CHLCC::TipsNotification::Get();
  const auto headerText = Vm::ScriptGetTextTableStrAddress(
      baseTipsNotification.TextTableId, tipsNotification.HeaderMessageId);
  Header =
      Label(headerText, tipsNotification.HeaderPosition,
            tipsNotification.HeaderFontSize, RendererOutlineMode::BottomRight,
            tipsNotification.HeaderColor);
  Header.OutlineAlphaEnabled = true;

  const auto beforeText = Vm::ScriptGetTextTableStrAddress(
      baseTipsNotification.TextTableId,
      baseTipsNotification.NotificationTextPart1MessageId);
  TextPartBefore =
      Label(beforeText, tipsNotification.TextStartPosition,
            tipsNotification.TextFontSize, RendererOutlineMode::BottomRight, 0);
  TextPartBefore.OutlineAlphaEnabled = true;

  const auto afterText = Vm::ScriptGetTextTableStrAddress(
      baseTipsNotification.TextTableId,
      baseTipsNotification.NotificationTextPart2MessageId);
  TextPartAfter =
      Label(afterText,
            tipsNotification.TextStartPosition +
                glm::vec2(TextPartBefore.Bounds.Width, 0.0f),
            tipsNotification.TextFontSize, RendererOutlineMode::BottomRight, 0);
  TextPartAfter.OutlineAlphaEnabled = true;

  TipName =
      Label("",
            tipsNotification.TextStartPosition +
                glm::vec2(TextPartBefore.Bounds.Width, 0.0f),
            tipsNotification.TextFontSize, RendererOutlineMode::BottomRight,
            static_cast<int>(tipsNotification.TipNameColorIndex));
  TipName.OutlineAlphaEnabled = true;

  FadeAnimation.DurationIn = baseTipsNotification.FadeInDuration;
  FadeAnimation.DurationOut = baseTipsNotification.FadeOutDuration;

  FadeOutAnimation = FadeAnimation;

  SlideAnimation.DurationIn = tipsNotification.SlideTime;

  HoldAnimation.DurationIn = tipsNotification.HoldTime;

  TipsAnimation.AddAnimation(FadeAnimation, 0.0f);
  TipsAnimation.AddAnimation(SlideAnimation, 0.0f);
  TipsAnimation.AddAnimation(HoldAnimation);
  TipsAnimation.AddAnimation(FadeOutAnimation, AnimationDirection::Out);
}

void TipsNotification::Update(const float dt) {
  TipsAnimation.Update(dt);

  const auto& tipsNotification = Profile::CHLCC::TipsNotification::Get();
  if (TipsAnimation.State == AnimationState::Stopped &&
      !NotificationQueue.empty()) {
    // Start display animation
    const auto tipNameAdr = NotificationQueue.front();
    const auto [buffers, tipsScrBufId] = TipsSystem::GetTipsScriptBufferCtx();
    TipName.SetText(Vm::BufferOffsetContext{.Buffers = buffers,
                                            .BufferId = tipsScrBufId,
                                            .IpOffset = tipNameAdr},
                    tipsNotification.TextStartPosition +
                        glm::vec2(TextPartBefore.Bounds.Width, 0.0f),
                    tipsNotification.TextFontSize,
                    RendererOutlineMode::BottomRight,
                    static_cast<int>(tipsNotification.TipNameColorIndex));
    NotificationQueue.pop();

    TipsAnimation.StartIn(true);

    FirstIsRendering = FirstInQueue;
    FirstInQueue = false;
  }

  if (TipsAnimation.State != AnimationState::Stopped) {
    // Update labels
    const float slideProgress =
        std::sin(SlideAnimation.Progress * std::numbers::pi_v<float> / 2.0f);
    TextPartBefore.MoveTo(tipsNotification.TextTargetPosition * slideProgress +
                          tipsNotification.TextStartPosition *
                              (1.0f - slideProgress));
    TipName.MoveTo(TextPartBefore.Bounds.TopRight());
    TextPartAfter.MoveTo(TipName.Bounds.TopRight());

    // Don't fade out if not the last entry in the queue,
    // and don't fade in if not the first
    float alpha = 1.0f;
    if (FadeOutAnimation.State == AnimationState::Playing) {  // Fading out
      if (NotificationQueue.empty()) alpha = FadeOutAnimation.Progress;
    } else if (FirstIsRendering) {  // Fading in
      alpha = FadeAnimation.Progress;
    }

    Header.Tint.a = alpha;
    TextPartBefore.Tint.a = alpha;
    TipName.Tint.a = alpha;
    TextPartAfter.Tint.a = alpha;

    Header.OutlineAlpha = alpha / 2.0f;
    TextPartBefore.OutlineAlpha = alpha / 2.0f;
    TipName.OutlineAlpha = alpha / 2.0f;
    TextPartAfter.OutlineAlpha = alpha / 2.0f;
  }
}

void TipsNotification::Render() {
  if (TipsAnimation.State == AnimationState::Stopped) return;

  Renderer->EnableScissor();
  Renderer->SetScissorRect(
      Profile::CHLCC::TipsNotification::Get().RenderBounds);

  Header.Render();
  TextPartBefore.Render();
  TipName.Render();
  TextPartAfter.Render();

  Renderer->DisableScissor();
}

void TipsNotification::AddTip(const int tipId) {
  FirstInQueue |= TipsAnimation.State == AnimationState::Stopped &&
                  NotificationQueue.empty();

  const auto* const record = TipsSystem::GetTipRecord(tipId);
  NotificationQueue.push(record->StringAdr[0]);
}

}  // namespace CHLCC
}  // namespace Impacto
