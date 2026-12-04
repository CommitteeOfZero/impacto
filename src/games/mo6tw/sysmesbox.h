#pragma once

#include "../../ui/sysmesbox.h"
#include "../../ui/widgets/button.h"

namespace Impacto {
namespace UI {
namespace MO6TW {

class SysMesBox final : public UI::SysMesBox {
 public:
  virtual void Render() override;

 private:
  void AddMessageItems() override;
  void AddChoiceItems() override;
};

}  // namespace MO6TW
}  // namespace UI
}  // namespace Impacto