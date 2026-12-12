#pragma once

#include "../../animation.h"
#include "../../ui/menu.h"
#include "../../ui/widgets/group.h"
#include "../../ui/widgets/button.h"
#include "../../ui/widgets/chlcc/titlebutton.h"
#include "introsequence.h"
#include <functional>

namespace Impacto {
namespace UI {
namespace CHLCC {

namespace TitleMenuMode {
namespace PS3 {
enum Mode : uint8_t {
  IntroAnimation = 0,
  PressStart = 1,
  EmptyBackground = 2,
  MainEntriesFading = 3,
  MainEntriesControl = 4,
  // 5 and 6 go unused
  LoadSubEntriesFading = 7,
  LoadSubEntriesControl = 8,
  ExtraSubEntriesFading = 9,
  ExtraSubEntriesControl = 10,
  SystemSubEntriesFading = 11,
  SystemSubEntriesControl = 12,
};
}  // namespace PS3

// also has 1, 4, 5, 12, 16
namespace Switch {
enum Mode : uint8_t {
  IntroAnimation = 0,
  PressStart = 2,
  MainEntriesFading = 3,
  PreMainState = 9,  // some intermediary state
  MainEntriesControl = 10,
  SubMenu = 11,
};
}  // namespace Switch
}  // namespace TitleMenuMode

class TitleMenu : public Menu {
 public:
  // void Update(float dt) override;
  // void Render() override;

  Animation PressToStartAnimation;
  Animation PrimaryFadeAnimation;
  Animation SecondaryFadeAnimation;
  Animation SpinningCircleAnimation;
  Animation SpinningCircleFlashingAnimation;

  void ExitButtonOnClick(Widgets::Button* target);

  void DrawTitleMenuBackGraphics() const;
  void DrawSpinningCircle(float alpha) const;

 protected:
  using ButtonClickHandler = std::function<void(Widgets::Button*)>;

  TitleMenu();
  void TryAddExitButton();
  virtual void MenuButtonOnClick(Widgets::Button* target) = 0;
  void CreateLoadItems(const ButtonClickHandler& onClick);
  void CreateLockedExtraItems(const ButtonClickHandler& onClick);
  void CreateUnlockedExtraItems(const ButtonClickHandler& onClick);

  Widgets::Group* MainItems;
  Widgets::CHLCC::TitleButton* Start;
  Widgets::CHLCC::TitleButton* Load;
  Widgets::CHLCC::TitleButton* Extra;
  Widgets::CHLCC::TitleButton* System;
  std::optional<std::reference_wrapper<Widgets::CHLCC::TitleButton>> Exit;

  Widgets::Group* LoadItems;
  Widgets::CHLCC::TitleButton* SubLoad;
  Widgets::CHLCC::TitleButton* QuickLoad;

  Widgets::Group* CurrentExtraItems;
  Widgets::Group* LockedExtraItems;
  Widgets::Group* UnlockedExtraItems;
  Widgets::CHLCC::TitleButton* ClearList;
  Widgets::CHLCC::TitleButton* CGLibrary;
  Widgets::CHLCC::TitleButton* SoundLibrary;
  Widgets::CHLCC::TitleButton* MovieLibrary;
  Widgets::CHLCC::TitleButton* Tips;
  Widgets::CHLCC::TitleButton* Trophy;

  Impacto::CHLCC::IntroSequence IntroSequence;

  void ResetIntroSequence();
};

}  // namespace CHLCC
}  // namespace UI
}  // namespace Impacto