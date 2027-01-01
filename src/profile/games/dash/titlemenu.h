#pragma once

#include "../../../spritesheet.h"
#include "../../../games/dash/titlemenu.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace Dash {
class TitleMenu : public ProfileBase<TitleMenu, ProfileId::Dash> {
 public:
  void ConfigureImpl();

  Sprite BackgroundSprite;
};
}  // namespace Dash
}  // namespace Profile
}  // namespace Impacto