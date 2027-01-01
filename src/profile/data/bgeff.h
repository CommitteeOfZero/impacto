#pragma once
#include "../profilebase.h"

namespace Impacto {
namespace Profile {
class BgEff : public ProfileBase<BgEff> {
 public:
  enum class BgEffTypeEnum : uint8_t {
    Disabled,
    FullscreenMask,
    TopRightQuadrantMask,
  };

  BgEffTypeEnum BgFrameEffectType = BgEffTypeEnum::Disabled;
  BgEffTypeEnum BgChaEffectType = BgEffTypeEnum::Disabled;

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto