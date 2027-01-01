#pragma once

#include "../../ui/ui.h"
#include "../profilebase.h"

namespace Impacto {
namespace Profile {
class CommonMenu : public ProfileBase<CommonMenu> {
 public:
  UI::CommonMenuType Type = UI::CommonMenuType::None;

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto