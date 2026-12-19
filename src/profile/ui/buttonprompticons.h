#pragma once

#include <ankerl/unordered_dense.h>
#include <string>

#include "../../inputsystem.h"
#include "../../spritesheet.h"

namespace Impacto {
namespace Profile {
namespace ButtonPromptIcons {

inline ankerl::unordered_dense::map<Input::ControllerButton, Sprite>
    ControllerButtonIcons;
inline ankerl::unordered_dense::map<Input::ControllerAxis, Sprite>
    ControllerAxisIcons;
inline ankerl::unordered_dense::map<std::string, Sprite> ControllerSpecialIcons;

inline ankerl::unordered_dense::map<Input::KeyboardScanCode, Sprite>
    KeyboardKeyIcons;
inline ankerl::unordered_dense::map<std::string, Sprite> KeyboardSpecialIcons;

void Configure();

}  // namespace ButtonPromptIcons
}  // namespace Profile
}  // namespace Impacto
