#pragma once

#include "../../../spritesheet.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CCLCC {
class HelpMenu : public ProfileBase<HelpMenu, ProfileId::CCLCC> {
 public:
  std::vector<Sprite> ManualPages;

  float FadeInDuration{};
  float FadeOutDuration{};
  float NextPageInDuration{};
  float NextPageOutDuration{};

  void ConfigureImpl();
};
}  // namespace CCLCC
}  // namespace Profile
}  // namespace Impacto