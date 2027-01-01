#pragma once

#include "../../../text/text.h"
#include "../../../spritesheet.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CCLCC {
class TipsNotification
    : public ProfileBase<TipsNotification, ProfileId::CCLCC> {
 public:
  void ConfigureImpl();

  Sprite NotificationBackground;

  float BackgroundPositionX{};
  float BackgroundPositionYOffset{};
  float NotificationPositionX{};
  float NotificationPositionYOffset{};
  float TimerDuration{};
  float MoveAnimationDuration{};

  DialogueColorPair TipNameColor{};
  DialogueColorPair NotificationTextColor{};
  float FontSize{};
};
}  // namespace CCLCC
}  // namespace Profile
}  // namespace Impacto