#include "input.h"

#include "../../impacto.h"
#include "../../mem.h"
#include "../../inputsystem.h"
#include "../../profile/configsystem.h"
#include "../../animation.h"
#include "../../profile/vm.h"
#include "../../profile/scriptinput.h"
#include "../../profile/scriptvars.h"
#include "../../profile/profile_internal.h"

namespace Impacto {
namespace Vm {
namespace Interface {

using namespace Impacto::Profile::ScriptVars;

uint32_t GetPadInputButtonDown(InputDownType downType) {
  switch (downType) {
    case InputDownType::IsDown:
      return PADinputButtonIsDown;
    case InputDownType::WentDown:
      return PADinputButtonWentDown;
    case InputDownType::RepeatDown:
      return PADinputButtonRepeatDown;
    case InputDownType::RepeatAccelDown:
      return PADinputButtonRepeatAccelDown;

    default: {
      ImpLog(LogLevel::Error, LogChannel::General,
             "Unexpected InputDownType {:d}", static_cast<int>(downType));
      return 0;
    }
  }
}

void UpdatePADcustomType(int type) {
  if (type == 0) {
    PADcustom = Profile::ScriptInput::Get().PADcustomA;
  } else {
    PADcustom = Profile::ScriptInput::Get().PADcustomB;
  }
}

static std::array<float, 32> PADIsDownTime{};
static float PADRepeatClock = 0.0f;
static float PADAccel1Clock = 0.0f;
static float PADAccel2Clock = 0.0f;

enum class PADInputType { WentDown, IsDown };

static void UpdateFromPADCode(PADinput PADcode, PADInputType type) {
  const auto& scriptInput = Profile::ScriptInput::Get();
  const auto KBcustomMappings = scriptInput.PADToKBcustom.find(PADcode);
  const auto GPcode = scriptInput.PADToController.find(PADcode);
  const auto GPAcode = scriptInput.PADToControllerAxis.find(PADcode);
  const auto MScode = scriptInput.PADToMouse.find(PADcode);

  const auto& axisDownLightArr = type == PADInputType::WentDown
                                     ? Input::ControllerAxisWentDownLight
                                     : Input::ControllerAxisIsDownLight;
  [[maybe_unused]] const auto& axisDownHeavyArr =
      type == PADInputType::WentDown ? Input::ControllerAxisWentDownHeavy
                                     : Input::ControllerAxisIsDownHeavy;
  const auto& mouseDownArr = type == PADInputType::WentDown
                                 ? Input::MouseButtonWentDown
                                 : Input::MouseButtonIsDown;
  const auto& kbDownArr = type == PADInputType::WentDown
                              ? Input::KeyboardButtonWentDown
                              : Input::KeyboardButtonIsDown;
  const auto& gpDownArr = type == PADInputType::WentDown
                              ? Input::ControllerButtonWentDown
                              : Input::ControllerButtonIsDown;

  auto& padInputButton = type == PADInputType::WentDown ? PADinputButtonWentDown
                                                        : PADinputButtonIsDown;
  auto& padInputMouse = type == PADInputType::WentDown ? PADinputMouseWentDown
                                                       : PADinputMouseIsDown;

  const auto padToKbPred = [&kbDownArr, &type](auto const& kbMapping) {
    using KeyboardPadMapping = Profile::ScriptInput::KeyboardPadMapping;
    using enum KeyboardPadMapping::InputMode;
    KeyboardPadMapping::InputMode mask =
        (type == PADInputType::WentDown) ? Tap : Held;
    return (kbMapping.Mode & mask) &&
           GetKbCustom(kbMapping.Id,
                       [&kbDownArr](int id) { return kbDownArr[id]; });
  };

  const bool isKbDown =
      KBcustomMappings != scriptInput.PADToKBcustom.end() &&
      std::any_of(KBcustomMappings->second.begin(),
                  KBcustomMappings->second.end(), padToKbPred);

  const bool isGpDown =
      GPcode != scriptInput.PADToController.end() && gpDownArr[GPcode->second];
  const auto checkAxis = [&](auto axisDownArr) {
    if (GPAcode != Profile::ScriptInput::Get().PADToControllerAxis.end()) {
      if (axisDownArr[GPAcode->second.first] &&
          Input::ControllerAxisValue[GPAcode->second.first] *
                  (float)GPAcode->second.second >
              0.0f)
        return true;
    }
    return false;
  };

  const auto checkPadDirectional = [&PADcode]() {
    if (PADcode == PAD1UP_DIRECT || PADcode == PAD1UP_RS ||
        PADcode == PAD1UP_LS)
      PADcode |= PAD1UP;
    if (PADcode == PAD1DOWN_DIRECT || PADcode == PAD1DOWN_RS ||
        PADcode == PAD1DOWN_LS)
      PADcode |= PAD1DOWN;
    if (PADcode == PAD1LEFT_DIRECT || PADcode == PAD1LEFT_RS ||
        PADcode == PAD1LEFT_LS)
      PADcode |= PAD1LEFT;
    if (PADcode == PAD1RIGHT_DIRECT || PADcode == PAD1RIGHT_RS ||
        PADcode == PAD1RIGHT_LS)
      PADcode |= PAD1RIGHT;
    return PADcode;
  };

  const bool isGPAxisDown = checkAxis(axisDownLightArr);
  const bool isMsDown =
      MScode != scriptInput.PADToMouse.end() && mouseDownArr[MScode->second];
  if (isGPAxisDown &&
      Input::ControllerAxisValue[GPAcode->second.first] >
          (float)GPAcode->second.second * Input::ControllerAxisLightThreshold)
    padInputButton |= PADcode;
  if (isKbDown || isGpDown || isGPAxisDown) {
    padInputButton |= checkPadDirectional();
  }
  if (isMsDown) padInputMouse |= PADcode;
}

void UpdatePADHoldInput(float dt) {
  constexpr float frameTime = 1 / 60.0f;
  static uint32_t previousIsDown = 0;

  PADinputButtonRepeatDown = 0;
  PADinputButtonRepeatAccelDown = 0;

  PADRepeatClock += dt;
  PADAccel1Clock += dt;
  PADAccel2Clock += dt;

  bool repeatCycle = false;
  bool accel1Cycle = false;
  bool accel2Cycle = false;

  // Reset clocks at intervals so all buttons sync
  if (PADRepeatClock >= 4 * frameTime) {
    repeatCycle = true;
    PADRepeatClock = 0.0f;
  }
  if (PADAccel1Clock >= 2 * frameTime) {
    accel1Cycle = true;
    PADAccel1Clock = 0.0f;
  }
  if (PADAccel2Clock >= 1 * frameTime) {
    accel2Cycle = true;
    PADAccel2Clock = 0.0f;
  }

  for (int i = 0; i < 32; i++) {
    uint32_t PADcode = 1 << (uint8_t)i;
    if ((PADinputButtonIsDown & PADcode) == 0) {
      PADIsDownTime[i] = 0.0f;
      continue;
    }

    if (!(previousIsDown & PADcode)) {
      PADinputButtonRepeatDown |= PADcode;
      PADinputButtonRepeatAccelDown |= PADcode;
    }

    PADIsDownTime[i] += dt;
    if (PADIsDownTime[i] >= 90 * frameTime) {
      if (PADIsDownTime[i] < 180) {
        if (accel1Cycle) PADinputButtonRepeatAccelDown |= PADcode;

      } else {
        if (accel2Cycle) PADinputButtonRepeatAccelDown |= PADcode;
      }
    }

    if (PADIsDownTime[i] >= 30 * frameTime) {
      if (repeatCycle) {
        PADinputButtonRepeatDown |= PADcode;
        if (PADIsDownTime[i] < 90 * frameTime) {
          PADinputButtonRepeatAccelDown |= PADcode;
        }
      }
    }
  }

  previousIsDown = PADinputButtonIsDown;
}

void UpdateKBHoldInput(float dt) {
  static std::array<float, SDL_SCANCODE_COUNT> KBIsDownTime{};
  constexpr float frameTime = 1 / 60.0f;
  for (size_t i = 0; i < KBinputHeldDown.size(); i++) {
    if (Input::KeyboardButtonIsDown[i]) {
      KBIsDownTime[i] += dt;
      KBinputHeldDown[i] = KBIsDownTime[i] >= frameTime * 8;
    } else {
      KBIsDownTime[i] = 0.0f;
      KBinputHeldDown[i] = false;
    }
  }
}

void ResetPADHoldTimer(uint32_t PADcode) {
  for (uint8_t i = 0; i < 32; ++i) {
    if (PADcode & (1 << i)) PADIsDownTime[i] = 0.0f;
  }
}

void UpdatePADInput() {
  PADinputButtonWentDown = 0;
  PADinputMouseWentDown = 0;
  PADinputButtonIsDown = 0;
  PADinputMouseIsDown = 0;
  for (uint32_t i = 0; i < 32; i++) {
    auto PADcode = static_cast<PADinput>(1u << (uint8_t)i);
    UpdateFromPADCode(PADcode, PADInputType::WentDown);
    UpdateFromPADCode(PADcode, PADInputType::IsDown);
  }

  // Sync scroll & touch flick down with backlog keyboard key.
  if (Input::MouseWheelDeltaY != 0 || Input::TouchFlickDown) {
    ForEachKbCustom(52, [](Input::KeyboardScanCode scancode) {
      Input::KeyboardButtonWentDown[scancode] = true;
    });
  }

  for (auto const& [PADcode, mouseButton] :
       Profile::ScriptInput::Get().PADToMouse) {
    if (mouseButton == SDL_BUTTON_LEFT) {
      if (Input::TouchTapCount == 1) PADinputMouseWentDown |= PADcode;
      if (Input::TouchHeldDown) PADinputMouseIsDown |= PADcode;
    } else if (mouseButton == SDL_BUTTON_RIGHT &&
               (Input::TouchTapCount == 2 || Input::TouchPinchIn))
      PADinputMouseWentDown |= PADcode;
  }
}

// TODO: Make this configurable per game
// I have no idea why they have a million things for controls...
bool GetControlState(ControlType::ControlTypeEnum controlId,
                     InputDownType downType) {
  using namespace Impacto::Profile::ConfigSystem;

  uint32_t padInputDown = GetPadInputButtonDown(downType);
  if (downType == InputDownType::IsDown) {
    padInputDown |= Interface::PADinputMouseIsDown;
  } else if (downType == InputDownType::WentDown) {
    padInputDown |= Interface::PADinputMouseWentDown;
  }

  using namespace ControlType;
  switch (controlId) {
    case OK:
      return padInputDown & PADcustom[5];
    case Back:
      return padInputDown & PADcustom[6];
    case Hide:
      return PADcustom[11] ? (PADcustom[11] & PADinputButtonWentDown)
                           : (PADcustom[6] & PADinputButtonWentDown) ||
                                 Input::TouchFlickUp;
    case NextMessage:
      return padInputDown & PADcustom[23];
    case ForceSkip:
      return padInputDown & PADcustom[7];
    case SkipMode:
      return padInputDown & PADcustom[8];
    case AutoMode:
      return padInputDown & PADcustom[9];
    case QuickSave:
      return padInputDown & PADcustom[13];
    case MainMenu:
      return padInputDown & PADcustom[10];
    case Backlog:
      return padInputDown & PADcustom[12] || Input::TouchFlickDown ||
             Input::MouseWheelDeltaY < 0.0f;
    case Tips:
      return false;
    case MovieCancel:
    case LogoSkip:
      return padInputDown & PADcustom[14];
    case ResetOptions:
      return padInputDown & PAD1Y;
    case DelusionTriggerL:
      return padInputDown & PADcustom[36 + 2 * DirectionalInputForTrigger];
    case DelusionTriggerR:
      return padInputDown & PADcustom[37 + 2 * DirectionalInputForTrigger];
    default:
      return false;
  }
}

}  // namespace Interface
}  // namespace Vm
}  // namespace Impacto
