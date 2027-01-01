#pragma once

#include "../../ui/ui.h"
#include "../sprites.h"
#include "../profilebase.h"

namespace Impacto {
namespace Profile {
class SysMesBox : public ProfileBase<SysMesBox> {
 public:
  Impacto::UI::SysMesBoxType Type = Impacto::UI::SysMesBoxType::None;

  float TextMiddleY{};
  float TextX{};
  float AnimationSpeed{};
  float FadeInDuration{};
  float FadeOutDuration{};

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto