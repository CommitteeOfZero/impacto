#pragma once

#include "titlemenu.h"

namespace Impacto {
namespace UI {
namespace CHLCC_Switch {

class TitleMenu final : public CHLCC::TitleMenu {
 public:
  TitleMenu();

  void ContinueButtonOnClick(Widgets::Button* target);
  void ExtraButtonOnClick(Widgets::Button* target);
  void CostumeButtonOnClick(Widgets::Button* target);
  void MenuButtonOnClick(Widgets::Button* target) override;

  void Show() override;
  void Hide() override;
  void UpdateInput(float dt) override;
  void Update(float dt) override;
  void Render() override;

 private:
  Widgets::CHLCC::TitleButton* Help;
  Widgets::CHLCC::TitleButton* Costume;

  Widgets::Group* CurrentSubMenu = 0;
  bool StartedFade = false;
  bool InputLocked = false;

  void ShowSubMenu(Widgets::Group* subMenu, Widget* initialFocus);
  void HideCurrentSubMenu();
  void MainMenuUpdate();
  void AddCostumesButton();
  void RenderCostumeState();
};

}  // namespace CHLCC_Switch
}  // namespace UI
}  // namespace Impacto