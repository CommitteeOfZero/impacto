#pragma once

#include "../../ui/sysmesbox.h"
#include "../../ui/widgets/button.h"

namespace Impacto {
namespace UI {
namespace CHLCC {

struct SysMesBoxStar {
  float Angle;
  float RotationSpeed;
};

class SysMesBox final : public UI::SysMesBox {
 public:
  SysMesBox();

  virtual void Show() override;
  virtual void Update(float dt) override;
  virtual void Render() override;

 private:
  std::array<SysMesBoxStar, 14> LoadingStars;
  Animation LoadingStarsFadeAnimation;

  void AddMessageItems() override;
  void AddChoiceItems() override;
};

}  // namespace CHLCC
}  // namespace UI
}  // namespace Impacto