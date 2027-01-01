#pragma once

#include <ankerl/unordered_dense.h>

#include "../util.h"
#include "../inputsystem.h"
#include "../vm/interface/input.h"
#include "profilebase.h"
namespace Impacto {
namespace Profile {
class ScriptInput : public ProfileBase<ScriptInput> {
 public:
  enum InputAxisDir {
    AxisPos = 1,
    AxisNeg = -1,
  };

  struct KeyboardPadMapping {
    enum InputMode : uint8_t {
      Tap = 0b01,
      Held = 0b10,
      Any = Tap | Held,
    };

    uint8_t Id{};
    InputMode Mode;
  };

  ankerl::unordered_dense::map<Impacto::Vm::Interface::PADinput,
                               std::vector<KeyboardPadMapping>>
      PADToKBcustom;
  ankerl::unordered_dense::map<Impacto::Vm::Interface::PADinput, uint32_t>
      PADToMouse;
  ankerl::unordered_dense::map<Impacto::Vm::Interface::PADinput,
                               Input::ControllerButton>
      PADToController;
  ankerl::unordered_dense::map<Impacto::Vm::Interface::PADinput,
                               std::pair<Input::ControllerAxis, InputAxisDir>>
      PADToControllerAxis;

  std::vector<uint32_t> PADcustomA;
  std::vector<uint32_t> PADcustomB;

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto