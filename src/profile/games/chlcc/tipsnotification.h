#pragma once

#include "../../../text/text.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CHLCC {
class TipsNotification
    : public ProfileBase<TipsNotification, ProfileId::CHLCC> {
 public:
  int HeaderMessageId{};
  glm::vec2 HeaderPosition{};
  float HeaderFontSize{};
  DialogueColorPair HeaderColor{};

  glm::vec2 TextStartPosition{};
  glm::vec2 TextTargetPosition{};
  float TextFontSize{};
  size_t TipNameColorIndex{};

  float SlideTime{};
  float HoldTime{};

  RectF RenderBounds;

  void ConfigureImpl();
};
}  // namespace CHLCC
}  // namespace Profile
}  // namespace Impacto
