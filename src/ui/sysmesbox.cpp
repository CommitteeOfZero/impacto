#include "sysmesbox.h"

#include "widgets/label.h"
#include "../profile/ui/sysmesbox.h"
#include "../profile/scriptvars.h"

namespace Impacto {
namespace UI {

using namespace Impacto::Profile::SysMesBox;
using namespace Impacto::UI::Widgets;
using namespace Impacto::Profile::ScriptVars;

SysMesBox::SysMesBox() {
  FadeAnimation.DurationIn = FadeInDuration;
  FadeAnimation.DurationOut = FadeOutDuration;
  FadeAnimation.Direction = AnimationDirection::In;
  FadeAnimation.LoopMode = AnimationLoopMode::Stop;
}

void SysMesBox::Show() {
  MessageItems = std::make_unique<Widgets::Group>(this);
  ChoiceItems = std::make_unique<Widgets::Group>(this);

  AddMessageItems();
  AddChoiceItems();

  FadeAnimation.StartIn();
  MessageItems->Show();
  MessageItems->HasFocus = false;
  if (ChoiceCount != 0) ChoiceItems->Show();
  State = Showing;

  if (UI::FocusedMenu != nullptr) {
    LastFocusedMenu = UI::FocusedMenu;
    LastFocusedMenu->IsFocused = false;
  }
  IsFocused = true;
  UI::FocusedMenu = this;
}

void SysMesBox::Hide() {
  FadeAnimation.StartOut();
  Menu::Hide();
}

void SysMesBox::Update(float dt) {
  UpdateInput(dt);

  FadeAnimation.Update(dt);
  if (State != Hidden) {
    if (FadeAnimation.IsIn()) State = Shown;
    if (FadeAnimation.IsOut()) State = Hidden;

    if (IsFocused) {
      MessageItems->Update(dt);
      ChoiceItems->Update(dt);
    }
  }
}

void SysMesBox::UpdateInput(float dt) {
  if (!IsFocused) return;

  Menu::UpdateInput(dt);
  ChoiceItems->UpdateInput(dt);
}

void SysMesBox::Render() {}

void SysMesBox::AddMessage(Vm::BufferOffsetContext ctx) {
  Impacto::Vm::Sc3VmThread dummy;
  dummy.IpOffset = ctx.IpOffset;
  dummy.ScriptBufferId = ctx.BufferId;
  dummy.UseMSBBuffers = Profile::Vm::UseMsbStrings;

  Messages[MessageCount] =
      TextLayoutPlainLine(&dummy, 255, *Profile::Dialogue::DialogueFont,
                          TextFontSize, Profile::Dialogue::ColorTable[0], 1.0f,
                          glm::vec2(TextX, 0.0f), TextAlignment::Left);
  MessageWidths[MessageCount] = GetTextWidth(Messages[MessageCount]);
  MessageCount++;
}

void SysMesBox::AddChoice(Vm::BufferOffsetContext ctx) {
  Impacto::Vm::Sc3VmThread dummy;
  dummy.IpOffset = ctx.IpOffset;
  dummy.ScriptBufferId = ctx.BufferId;
  dummy.UseMSBBuffers = Profile::Vm::UseMsbStrings;
  Choices[ChoiceCount] =
      TextLayoutPlainLine(&dummy, 255, *Profile::Dialogue::DialogueFont,
                          TextFontSize, Profile::Dialogue::ColorTable[0], 1.0f,
                          glm::vec2(TextX, 0.0f), TextAlignment::Left);

  if (!Choices[ChoiceCount].empty()) {
    ChoiceWidths[ChoiceCount] = GetTextWidth(Choices[ChoiceCount]);
    ChoiceCount++;
  }
}

SysMesBox* SysMesBox::Current(uint32_t id) {
  auto it = MsgBoxes.find(id);
  return it == MsgBoxes.end() ? nullptr : it->second.get();
}

SysMesBox* SysMesBox::Push(uint32_t id) {
  auto it = MsgBoxes.find(id);
  if (it != MsgBoxes.end()) {
    it->second->Init();
    return it->second.get();
  }

  std::unique_ptr<SysMesBox> box(Factory());
  SysMesBox* boxPtr = box.get();
  MsgBoxes[id] = std::move(box);
  return boxPtr;
}

void SysMesBox::Pop(uint32_t id) { MsgBoxes.erase(id); }

void SysMesBox::ChoiceItemOnClick(Button* target) {
  ScrWork[SW_SYSSEL] = target->Id;
  ChoiceMade = true;
}

}  // namespace UI
}  // namespace Impacto