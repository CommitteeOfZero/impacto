#pragma once

#include "../../ui/ui.h"
#include "../profilebase.h"

namespace Impacto {
namespace Profile {
class HelpMenu : public ProfileBase<HelpMenu> {
 public:
  Impacto::UI::HelpMenuType Type = Impacto::UI::HelpMenuType::None;

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto
