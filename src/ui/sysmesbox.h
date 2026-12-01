#pragma once

#include "menu.h"
#include "../ui/widgets/group.h"
#include "../ui/widgets/button.h"
#include "../game.h"
#include "../text/textpage.h"

#include <map>
#include <memory>
#include <vector>

namespace Impacto {
namespace UI {

class SysMesBox : public Menu {
 public:
  SysMesBox();
  virtual ~SysMesBox() = default;

  virtual void Show() override;
  virtual void Hide() override;
  virtual void Update(float dt) override;
  virtual void UpdateInput(float dt) override;
  virtual void Render() override;

  void AddMessage(Vm::BufferOffsetContext str);
  virtual void AddChoice(Vm::BufferOffsetContext str);

  using SysMesBoxCreator = auto (*)() -> SysMesBox*;
  static inline SysMesBoxCreator Factory = nullptr;
  static inline Game::DrawComponentType DrawType =
      Game::DrawComponentType::None;
  static inline std::map<uint32_t, std::unique_ptr<SysMesBox>> MsgBoxes;

  static SysMesBox* Current(uint32_t id);
  static SysMesBox* Push(uint32_t id);
  static void Pop(uint32_t id);

  size_t GetMessageCount() const { return Messages.size(); }
  size_t GetChoiceCount() const { return Choices.size(); }

 protected:
  virtual void ChoiceItemOnClick(UI::Widgets::Button* target);

  virtual void AddMessageItems() = 0;
  virtual void AddChoiceItems() = 0;

  std::unique_ptr<Widgets::Group> MessageItems;
  std::unique_ptr<Widgets::Group> ChoiceItems;

  float BoxOpacity;
  struct Item {
    Item(std::vector<ProcessedTextGlyph>&& text)
        : Text(std::move(text)), Width(GetTextWidth(Text)) {}

    std::vector<ProcessedTextGlyph> Text;
    float Width = 0.0f;
  };
  std::vector<Item> Messages;
  std::vector<Item> Choices;
  float ChoiceX = 0.0f;

  Animation FadeAnimation;
};

}  // namespace UI
}  // namespace Impacto