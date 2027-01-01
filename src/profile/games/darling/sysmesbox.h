#pragma once

#include "../../../spritesheet.h"
#include "../../../games/darling/sysmesbox.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace Darling {
class SysMesBox : public ProfileBase<SysMesBox, ProfileId::Darling> {
 public:
  void ConfigureImpl();

  Sprite BoxPartLeft;
  Sprite BoxPartRight;
  Sprite BoxPartMiddle;
  Sprite BoxDecoration;
  Sprite SelectionHighlight;

  float BoxX{};
  float BoxY{};
  float ChoicePadding{};
  float ChoiceY{};
  float ChoiceXBase{};
  float MinMaxMesWidth{};
  float BoxMinimumWidth{};
  float BoxMiddleBaseX{};
  float BoxMiddleBaseWidth{};
  float BoxRightBaseWidth{};
  float BoxRightRemainPad{};
};
}  // namespace Darling
}  // namespace Profile
}  // namespace Impacto