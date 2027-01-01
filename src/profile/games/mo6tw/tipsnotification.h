#pragma once

#include "../../../spritesheet.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace MO6TW {
class TipsNotification
    : public ProfileBase<TipsNotification, ProfileId::MO6TW> {
 public:
  void ConfigureImpl();

  glm::vec2 AlertPosition{};
  int NotificationAlertMessageId{};
  glm::vec2 FinalNotificationPosition{};
  glm::vec2 InitialNotificationPosition{};
  RectF NotificationRenderingBounds;
  float TimerDuration{};
  float MoveAnimationDuration{};

  int AlertTextColorIndex{};
  int TipNameColorIndex{};
  float FontSize{};
};
}  // namespace MO6TW
}  // namespace Profile
}  // namespace Impacto