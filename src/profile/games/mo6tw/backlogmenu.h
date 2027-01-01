#pragma once

#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace MO6TW {

class BacklogMenu : public ProfileBase<BacklogMenu, ProfileId::MO6TW> {
 public:
  void ConfigureImpl();
};

}  // namespace MO6TW
}  // namespace Profile
}  // namespace Impacto