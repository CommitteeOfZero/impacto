#pragma once

#include <string>

#include "../../spritesheet.h"
#include "../../text/processedtextglyph.h"
#include "../profilebase.h"

namespace Impacto::Profile::Overlay {

class ToastNotification : public ProfileBase<ToastNotification> {
 public:
  struct AchievementNotificationConfig {
    float IconSize{};
    glm::vec2 IconOffset{};
    float TextGap{};

    float TitleFontSize{};
    float DescriptionFontSize{};
  };

  Sprite NotificationBackgroundSprite;
  std::string FontPath;

  float Scale{};

  float DisplayDuration{};
  float FadeDuration{};

  float TextPadding{};
  float TextSize{};
  float TextLineGap{};

  DialogueColorPair TextColors{};

  AchievementNotificationConfig AchievementNotification{};

  void ConfigureImpl();
};

void Configure();

}  // namespace Impacto::Profile::Overlay
