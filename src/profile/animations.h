#pragma once

#include <ankerl/unordered_dense.h>
#include "../spriteanimation.h"
#include "../util.h"
#include "profilebase.h"

namespace Impacto {
namespace Profile {

class Animations : public ProfileBase<Animations> {
 public:
  ankerl::unordered_dense::map<std::string, SpriteAnimationDef, string_hash,
                               std::equal_to<>>
      SpriteAnimations;

  ankerl::unordered_dense::map<std::string, FixedSpriteAnimationDef,
                               string_hash, std::equal_to<>>
      FixedSpriteAnimations;

  void ConfigureImpl();
};

}  // namespace Profile
}  // namespace Impacto