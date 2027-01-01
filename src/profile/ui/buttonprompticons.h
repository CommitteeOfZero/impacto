#pragma once

#include <ankerl/unordered_dense.h>
#include <string>

#include "../../inputsystem.h"
#include "../../spritesheet.h"
#include "../profilebase.h"

namespace Impacto {
namespace Profile {
class ButtonPromptIcons : public ProfileBase<ButtonPromptIcons> {
 public:
  ankerl::unordered_dense::map<Input::ControllerButton, Sprite>
      ControllerButtonIcons;
  ankerl::unordered_dense::map<Input::ControllerAxis, Sprite>
      ControllerAxisIcons;
  ankerl::unordered_dense::map<std::string, Sprite> ControllerSpecialIcons;

  ankerl::unordered_dense::map<Input::KeyboardScanCode, Sprite>
      KeyboardKeyIcons;
  ankerl::unordered_dense::map<std::string, Sprite> KeyboardSpecialIcons;

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto
