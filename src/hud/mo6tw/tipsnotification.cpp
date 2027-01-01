#include "tipsnotification.h"

#include "../../profile/scriptvars.h"
#include "../../impacto.h"
#include "../../mem.h"
#include "../../renderer/renderer.h"
#include "../../game.h"
#include "../../profile/hud/tipsnotification.h"
#include "../../profile/games/mo6tw/tipsnotification.h"
#include "../../data/tipssystem.h"
#include "../../ui/menu.h"

namespace Impacto {
namespace MO6TW {

using namespace Impacto::Profile::ScriptVars;
using namespace Impacto::UI;
using namespace Impacto::UI::Widgets;

TipsNotification::TipsNotification() {
  const auto& baseTipsNotification = Profile::TipsNotification::Get();
  FadeAnimation.DurationIn = baseTipsNotification.FadeInDuration;
  FadeAnimation.DurationOut = baseTipsNotification.FadeOutDuration;

  const auto& tipsNotification = Profile::MO6TW::TipsNotification::Get();
  Timer.DurationIn = tipsNotification.TimerDuration;
  Timer.LoopMode = AnimationLoopMode::Stop;

  AlertTitle = new Group(NULL);
  AlertTitle->FocusLock = true;
  AlertTitle->VisibilityState = Shown;
  AlertTitle->HasFocus = false;

  Notification = new Group(NULL);
  Notification->FocusLock = true;
  Notification->VisibilityState = Shown;
  Notification->HasFocus = false;

  auto textAlert = Vm::ScriptGetTextTableStrAddress(
      baseTipsNotification.TextTableId,
      tipsNotification.NotificationAlertMessageId);
  TextAlert = new Label(textAlert, tipsNotification.AlertPosition,
                        tipsNotification.FontSize, RendererOutlineMode::Full,
                        tipsNotification.AlertTextColorIndex);
  AlertTitle->Add(TextAlert);

  auto textBefore = Vm::ScriptGetTextTableStrAddress(
      baseTipsNotification.TextTableId,
      baseTipsNotification.NotificationTextPart1MessageId);
  TextPartBefore =
      new Label(textBefore, tipsNotification.FinalNotificationPosition,
                tipsNotification.FontSize, RendererOutlineMode::Full, 0);
  Notification->Add(TextPartBefore);
  auto textAfter = Vm::ScriptGetTextTableStrAddress(
      baseTipsNotification.TextTableId,
      baseTipsNotification.NotificationTextPart2MessageId);
  TextPartAfter =
      new Label(textAfter,
                glm::vec2(tipsNotification.FinalNotificationPosition.x +
                              TextPartBefore->Bounds.Width,
                          tipsNotification.FinalNotificationPosition.y),
                tipsNotification.FontSize, RendererOutlineMode::Full, 0);
  Notification->Add(TextPartAfter);
  TipName = new Label();
  Notification->Add(TipName);
  Notification->Bounds.X = tipsNotification.FinalNotificationPosition.x;
  Notification->Bounds.Y = tipsNotification.FinalNotificationPosition.y;
  Notification->RenderingBounds = tipsNotification.NotificationRenderingBounds;
}

void TipsNotification::Update(float dt) {
  FadeAnimation.Update(dt);
  Timer.Update(dt);
  Notification->Update(dt);
  if (!NotificationQueue.empty() && !FadeAnimation.IsIn()) {
    FadeAnimation.StartIn();
  }
  if (FadeAnimation.IsIn() && Timer.IsOut()) {
    Timer.StartIn();
    auto tipNameAdr = NotificationQueue.front();
    auto [buffers, tipsScrBufId] = TipsSystem::GetTipsScriptBufferCtx();
    const auto& tipsNotification = Profile::MO6TW::TipsNotification::Get();
    TipName->SetText(Vm::BufferOffsetContext{.Buffers = buffers,
                                             .BufferId = tipsScrBufId,
                                             .IpOffset = tipNameAdr},
                     {tipsNotification.FinalNotificationPosition.x +
                          TextPartBefore->Bounds.Width,
                      tipsNotification.FinalNotificationPosition.y},
                     tipsNotification.FontSize, RendererOutlineMode::Full,
                     tipsNotification.TipNameColorIndex);
    TipName->MoveTo(glm::vec2(tipsNotification.FinalNotificationPosition.x +
                                  TextPartBefore->Bounds.Width,
                              tipsNotification.FinalNotificationPosition.y));
    TextPartAfter->MoveTo(
        glm::vec2(tipsNotification.FinalNotificationPosition.x +
                      TextPartBefore->Bounds.Width + TipName->Bounds.Width,
                  tipsNotification.FinalNotificationPosition.y));

    NotificationQueue.pop();

    Notification->MoveTo(tipsNotification.InitialNotificationPosition);
    Notification->MoveTo(tipsNotification.FinalNotificationPosition,
                         tipsNotification.MoveAnimationDuration);
  }
  if (NotificationQueue.empty() && FadeAnimation.IsIn() && Timer.IsIn()) {
    FadeAnimation.StartOut();
  }
  if (Timer.IsIn()) Timer.Progress = 0.0f;
}

void TipsNotification::Render() {
  if (FadeAnimation.IsOut()) return;
  if (FadeAnimation.Progress > 0.0f) {
    float smoothedFade = glm::smoothstep(0.0f, 1.0f, FadeAnimation.Progress);
    AlertTitle->Tint.a = smoothedFade;
    AlertTitle->Render();
    if (Timer.State == AnimationState::Playing ||
        FadeAnimation.Direction == AnimationDirection::Out) {
      Notification->Tint.a = smoothedFade;
      Notification->Render();
    }
  }
}

void TipsNotification::AddTip(int tipId) {
  const auto* const record = TipsSystem::GetTipRecord(tipId);
  NotificationQueue.push(record->StringAdr[0]);
}

}  // namespace MO6TW
}  // namespace Impacto