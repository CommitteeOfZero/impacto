#include "sysmesbox.h"

#include "widgets/label.h"
#include "../text/textparser.h"
#include "../profile/ui/sysmesbox.h"
#include "../profile/scriptvars.h"

namespace Impacto {
namespace UI {

using namespace Impacto::Profile::SysMesBox;
using namespace Impacto::UI::Widgets;
using namespace Impacto::Profile::ScriptVars;

SysMesBox::SysMesBox() {
  FadeAnimation.DurationIn = Profile::SysMesBox::FadeInDuration;
  FadeAnimation.DurationOut = Profile::SysMesBox::FadeOutDuration;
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
  if (!Choices.empty()) ChoiceItems->Show();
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
  if (State != Hidden) State = Hiding;
}

void SysMesBox::Update(float dt) {
  UpdateInput(dt);

  FadeAnimation.Update(dt);
  if (State != Hidden) {
    if (FadeAnimation.IsIn())
      State = Shown;
    else if (FadeAnimation.IsOut()) {
      State = Hidden;

      if (LastFocusedMenu) {
        UI::FocusedMenu = LastFocusedMenu;
        LastFocusedMenu->IsFocused = true;
      } else {
        UI::FocusedMenu = nullptr;
      }
      IsFocused = false;
    }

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

  SystemMessageTextParserInst.ParseString(Messages.emplace_back(), &dummy);
}

void SysMesBox::AddChoice(Vm::BufferOffsetContext ctx) {
  Impacto::Vm::Sc3VmThread dummy;
  dummy.IpOffset = ctx.IpOffset;
  dummy.ScriptBufferId = ctx.BufferId;
  dummy.UseMSBBuffers = Profile::Vm::UseMsbStrings;

  SystemMessageTextParserInst.ParseString(Choices.emplace_back(), &dummy);
  if (Choices.back().Glyphs.empty()) {
    Choices.pop_back();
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