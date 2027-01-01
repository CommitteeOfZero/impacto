#pragma once

#include <optional>
#include "../../ui/menu.h"
#include "../../ui/widgets/group.h"
#include "../../ui/widgets/button.h"

namespace Impacto {
namespace UI {
namespace RNE {

class SystemMenu : public Menu {
 public:
  SystemMenu();

  void Show() override;
  void Hide() override;
  void Update(float dt) override;
  void Render() override;

  void MenuButtonOnClick(Widgets::Button* target);

  Animation* BackgroundAnimation = nullptr;
  Animation SkyMoveAnimation;
  Animation EntriesMoveAnimation;
  Animation HighlightAnimation;

 private:
  Widgets::Group* MainItems;
  Animation FadeAnimation;
  std::optional<int> LastFocusedButtonId;
};

}  // namespace RNE
}  // namespace UI
}  // namespace Impacto