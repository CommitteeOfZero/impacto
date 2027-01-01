#pragma once

#include "../text/fonts/font.h"
#include "../util.h"
#include <ankerl/unordered_dense.h>
#include "profilebase.h"

namespace Impacto {
namespace Profile {

class Fonts : public ProfileBase<Fonts> {
 public:
  ankerl::unordered_dense::map<std::string, Impacto::Fonts::Font*, string_hash,
                               std::equal_to<>>
      FontMap;

  void ConfigureImpl();
};

}  // namespace Profile
}  // namespace Impacto