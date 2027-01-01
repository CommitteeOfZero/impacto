#pragma once

#include "profilebase.h"

namespace Impacto {
namespace Profile {

class Vfs : public ProfileBase<Vfs> {
 public:
  void ConfigureImpl();
};

}  // namespace Profile
}  // namespace Impacto