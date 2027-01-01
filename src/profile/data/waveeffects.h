#pragma once
#include "../profilebase.h"

namespace Impacto {
namespace Profile {
class WaveEffects : public ProfileBase<WaveEffects> {
 public:
  uint32_t WaveMaxCount = 20;
  glm::u16vec2 BGWaveGridSize = {160, 90};

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto