#pragma once

#include "../game.h"

#include <cstdint>
#include <optional>
#include <string>
#include "profilebase.h"

namespace Impacto {
namespace Profile {
class Game : public ProfileBase<Game> {
 public:
  uint32_t LayerCount{};
  GameFeature GameFeatures{};

  std::string WindowName = "Impacto";
  std::optional<std::string> WindowIconPath;
  std::optional<std::string> CursorArrowPath;
  std::optional<std::string> CursorPointerPath;

  bool LayFileBigEndian{};
  bool CharaIsMvl{};

  size_t ScreenCaptureCount = 0;
  bool UseMoviePriority = false;
  bool UseWaveEffects = false;

  float LayFileTexXMultiplier{};
  float LayFileTexYMultiplier{};

  // The design coordinate system is: x,y from 0,0 to width,height,
  // origin is top left
  float DesignWidth{};
  float DesignHeight{};

  int PlatformId = 0;

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto