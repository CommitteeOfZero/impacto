#pragma once

#include "../../ui/ui.h"
#include "../../spritesheet.h"
#include "../profilebase.h"

namespace Impacto {
namespace Profile {
class OptionsMenu : public ProfileBase<OptionsMenu> {
 public:
  Impacto::UI::OptionsMenuType Type = Impacto::UI::OptionsMenuType::None;

  float FadeInDuration{};
  float FadeOutDuration{};

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto