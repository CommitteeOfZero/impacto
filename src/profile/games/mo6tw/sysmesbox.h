#pragma once

#include "../../../spritesheet.h"
#include "../../../games/mo6tw/sysmesbox.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace MO6TW {
class SysMesBox : public ProfileBase<SysMesBox, ProfileId::MO6TW> {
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
  float BoxMiddleRemainBase{};
  float BoxRightBaseX{};
  float BoxRightRemainPad{};
};
}  // namespace MO6TW
}  // namespace Profile
}  // namespace Impacto