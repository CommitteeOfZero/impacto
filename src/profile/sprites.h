#pragma once

#include "../spritesheet.h"
#include "../util.h"
#include <ankerl/unordered_dense.h>
#include "profilebase.h"

namespace Impacto {
namespace Profile {

class Sprites : public ProfileBase<Sprites> {
 public:
  ankerl::unordered_dense::map<std::string, SpriteSheet, string_hash,
                               std::equal_to<>>
      SpriteSheets;
  ankerl::unordered_dense::map<std::string, Sprite, string_hash,
                               std::equal_to<>>
      SpriteMap;

  void ConfigureImpl();
};

}  // namespace Profile
}  // namespace Impacto