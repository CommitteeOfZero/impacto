#pragma once

#include "../sprites.h"
#include "../../hud/tipsnotification.h"
#include "../profilebase.h"

namespace Impacto {
namespace Profile {

class TipsNotification : public ProfileBase<TipsNotification> {
 public:
  Impacto::TipsNotification::TipsNotificationType Type =
      Impacto::TipsNotification::TipsNotificationType::None;

  int TextTableId{};
  int NotificationTextPart1MessageId{};
  int NotificationTextPart2MessageId{};

  float FadeInDuration{};
  float FadeOutDuration{};

  void ConfigureImpl();

  static void CreateInstance();
};

}  // namespace Profile
}  // namespace Impacto