#pragma once

#include "../sprites.h"
#include "../../ui/mapsystem.h"
#include "../profilebase.h"

namespace Impacto {
namespace Profile {

class MapSystem : public ProfileBase<MapSystem> {
 public:
  void ConfigureImpl();

  static void CreateInstance();
};

}  // namespace Profile
}  // namespace Impacto