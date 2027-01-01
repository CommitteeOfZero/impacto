#pragma once

#include <glm/glm.hpp>
#include <vector>
#include <ankerl/unordered_dense.h>
#include "../renderer/3d/model.h"
#include "profilebase.h"

namespace Impacto {
namespace Profile {
class Scene3D : public ProfileBase<Scene3D> {
 public:
  LKMVersion Version = LKMVersion::RNE;

  int MaxRenderables{};

  glm::vec3 DefaultCameraPosition{};
  glm::vec3 DefaultCameraTarget{};
  float DefaultFov{};

  float AnimationDesignFrameRate{};

  std::vector<std::pair<uint32_t, int16_t>> AnimationParseBlacklist;

  struct AnimationDef {
    uint32_t CharacterId;
    int16_t AnimId;
    bool OneShot = false;
    float LoopStart = 0.0f;
    float LoopEnd = 0.0f;
  };

  class CharacterDef {
   public:
    uint32_t CharacterId;
    int16_t IdleAnimation;
    std::vector<uint32_t> Models;
    ankerl::unordered_dense::map<int16_t, AnimationDef> Animations;
  };

  ankerl::unordered_dense::map<uint32_t, CharacterDef> Characters;
  ankerl::unordered_dense::map<uint32_t, uint32_t> ModelsToCharacters;

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto