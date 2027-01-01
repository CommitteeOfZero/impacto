#pragma once

#include "../../ui/ui.h"
#include "../../spritesheet.h"
#include "../profilebase.h"

namespace Impacto {
namespace Profile {
class TrophyMenu : public ProfileBase<TrophyMenu> {
 public:
  Impacto::UI::TrophyMenuType Type = Impacto::UI::TrophyMenuType::None;

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto