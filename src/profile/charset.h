#pragma once

#include "../impacto.h"
#include <ankerl/unordered_dense.h>
#include "profilebase.h"

namespace Impacto {
namespace Profile {
class Charset : public ProfileBase<Charset> {
 public:
  ankerl::unordered_dense::map<uint32_t, uint16_t> CharacterToSc3;

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto