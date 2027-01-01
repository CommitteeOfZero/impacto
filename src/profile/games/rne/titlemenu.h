#pragma once

#include "../../../spritesheet.h"
#include "../../../games/rne/titlemenu.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace RNE {
class TitleMenu : public ProfileBase<TitleMenu, ProfileId::RNE> {
 public:
  void ConfigureImpl();

  Sprite LineSprite;
  Sprite CopyrightSprite;
  Sprite EliteSprite;
  Sprite LogoSprite;

  float PreTitleAnimDurationIn{};
  float PreTitleAnimDurationOut{};

  float LineWidth{};
  float CopyrightWidth{};
  float EliteHeight{};
  float LogoWidth{};
  float LineX{};
  float LineY{};
  float CopyrightX{};
  float CopyrightY{};
  float EliteX{};
  float EliteY{};
  float LogoX{};
  float LogoY{};
};
}  // namespace RNE
}  // namespace Profile
}  // namespace Impacto