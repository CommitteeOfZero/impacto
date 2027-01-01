#pragma once
#include "../../../games/cclcc/yesnotrigger.h"
#include "../../../spritesheet.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CCLCC {
class YesNoTrigger : public ProfileBase<YesNoTrigger, ProfileId::CCLCC> {
 public:
  void ConfigureImpl();

  static constexpr int BackgroundPositionsNum = 8;
  static constexpr int YesNoDataSize = 20;

  Sprite YesNoBackground0;
  Sprite YesNoBackground1;
  Sprite YesNoBackground2;
  Sprite YesNoBackground3;
  Sprite YNChipBlurBg0;
  Sprite YNChipBlurBg1;
  Sprite YNChipBlurBg2;
  Sprite YN1YesChipSmall;
  Sprite YN1YesChipLarge;
  Sprite YN1NoChipSmall;
  Sprite YN1NoChipLarge;
  Sprite YN2YesChipSmall;
  Sprite YN2YesChipLarge;
  Sprite YN2NoChipSmall;
  Sprite YN2NoChipLarge;
  Sprite StarChip;
  Sprite YesNoBlurMask;
  float StarRotationDegPerSec{};

  glm::vec2 BackgroundPositions[BackgroundPositionsNum]{};
  UI::CCLCC::YesNoTrigger::YesNoPositions YesNoData1[YesNoDataSize]{};
  UI::CCLCC::YesNoTrigger::YesNoPositions YesNoData2[YesNoDataSize]{};
};
}  // namespace CCLCC
}  // namespace Profile
}  // namespace Impacto