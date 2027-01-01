#include "inputsystem.h"
#include <SDL3/SDL_timer.h>
// #include "window.h"
#include <ankerl/unordered_dense.h>
#include "renderer/renderer.h"

#include "profile/game.h"
#include "log.h"
#include "userconfig.h"

namespace Impacto {
namespace Input {
static constexpr std::chrono::milliseconds LongPressTime(500);
// nonscaled pixels
static constexpr float MaxTapSlop = 16.0f;
static constexpr float FlingMinDistance = 40.0f;
// nonscaled pixels per second
static constexpr float FlingMinVelocity = 400.0f;
static constexpr float PinchInMaxScale = 0.7f;
static constexpr std::chrono::milliseconds PinchInMaxTime(500);
static constexpr std::chrono::milliseconds TapGroupWindow(80);

struct TouchState {
  SDL_FingerID FingerId;
  glm::vec2 StartPos;
  glm::vec2 LastPos;
  glm::vec2 StartWindowPos;
  std::chrono::nanoseconds StartTime;
  bool Tappable;
  bool Flickable;
};
static std::array<std::optional<TouchState>, FingerTapMax> CurrentFingers{};

struct PendingTapGroup {
  std::chrono::nanoseconds FirstUpTime;
  int8_t Count = 0;
};
static std::optional<PendingTapGroup> PendingTaps;
static bool NoPinchGesture = false;

static bool HardwareFaceButtonsAreSwapped(SDL_Gamepad* gamepad) {
  if (gamepad == nullptr) return false;

  return SDL_GetGamepadButtonLabel(gamepad, SDL_GAMEPAD_BUTTON_SOUTH) ==
         SDL_GAMEPAD_BUTTON_LABEL_B;
}

static SDL_GamepadButton NormalizeFaceButton(SDL_JoystickID which,
                                             SDL_GamepadButton button) {
  auto swapSouthEast = [](SDL_GamepadButton button) {
    return button == SDL_GAMEPAD_BUTTON_SOUTH ? SDL_GAMEPAD_BUTTON_EAST
                                              : SDL_GAMEPAD_BUTTON_SOUTH;
  };

  if (button != SDL_GAMEPAD_BUTTON_SOUTH && button != SDL_GAMEPAD_BUTTON_EAST) {
    return button;
  }

  if (HardwareFaceButtonsAreSwapped(SDL_GetGamepadFromID(which))) {
    button = swapSouthEast(button);
  }

  if (UserConfig::CommonSettings.SwapConfirmCancelButtons) {
    button = swapSouthEast(button);
  }

  return button;
}

bool FaceButtonsFlipped() {
  bool flipped = false;
  int count = 0;
  if (SDL_JoystickID* ids = SDL_GetGamepads(&count)) {
    if (count > 0)
      flipped = HardwareFaceButtonsAreSwapped(SDL_GetGamepadFromID(ids[0]));
    SDL_free(ids);
  }
  if (UserConfig::CommonSettings.SwapConfirmCancelButtons) flipped = !flipped;
  return flipped;
}

void BeginFrame() {
  using std::chrono::nanoseconds;
  memset(ControllerButtonWentDown, false, sizeof(ControllerButtonWentDown));
  memset(ControllerAxisWentDownLight, false,
         sizeof(ControllerAxisWentDownLight));
  memset(ControllerAxisWentDownHeavy, false,
         sizeof(ControllerAxisWentDownHeavy));
  memset(MouseButtonWentDown, false, sizeof(MouseButtonWentDown));
  memset(KeyboardButtonWentDown, false, sizeof(KeyboardButtonWentDown));
  PrevMousePos = CurMousePos;

  MouseWheelDeltaX = MouseWheelDeltaY = 0;

  TouchTapCount = 0;
  if (PendingTaps && nanoseconds(SDL_GetTicksNS()) - PendingTaps->FirstUpTime >
                         TapGroupWindow) {
    TouchTapCount = PendingTaps->Count;
    PendingTaps.reset();
  }
  const bool isTouchHeld = CurrentFingers[0].has_value() &&
                           ((CurrentFingers[0]->StartTime + LongPressTime <=
                             nanoseconds(SDL_GetTicksNS())) ||
                            !CurrentFingers[0]->Tappable);
  if (!TouchHeldDown && isTouchHeld) {
    CurrentFingers[0]->Tappable = false;
    InitMousePos = CurMousePos;
  }
  TouchHeldDown = isTouchHeld;
  TouchFlickLeft = false;
  TouchFlickRight = false;
  TouchFlickDown = false;
  TouchFlickUp = false;
  TouchPinchIn = false;
}

static glm::vec2 SDLMouseCoordsToDesign(int x, int y) {
  RectF viewport =
      Window->GetLogicalViewport();  // aspect-fit box in logical/window space
  glm::vec2 result;
  result.x = ((float)x - viewport.X) *
             (Profile::Game::Get().DesignWidth / viewport.Width);
  result.y = ((float)y - viewport.Y) *
             (Profile::Game::Get().DesignHeight / viewport.Height);
  return result;
}

static glm::vec2 TouchCoordsToDesign(float x, float y) {
  return SDLMouseCoordsToDesign((int)(x * (float)Window->LogicalWindowWidth),
                                (int)(y * (float)Window->LogicalWindowHeight));
}

static glm::vec2 TouchCoordsToWindow(float x, float y) {
  return {x * (float)Window->WindowWidth, y * (float)Window->WindowHeight};
}

static void HandleTaps(SDL_TouchFingerEvent const& fingerUpEvent, bool tappable,
                       TouchState const& liftedFinger) {
  using namespace std::chrono;
  assert(fingerUpEvent.type == SDL_EVENT_FINGER_UP);
  const nanoseconds now = nanoseconds(fingerUpEvent.timestamp);
  const nanoseconds elapsedTime = now - liftedFinger.StartTime;
  if (tappable && elapsedTime < LongPressTime) {
    if (!PendingTaps || (now - PendingTaps->FirstUpTime) > TapGroupWindow) {
      PendingTaps = PendingTapGroup{now, 1};
    } else {
      PendingTaps->Count++;
    }
    if (PendingTaps->Count == 1) {
      CurMousePos = liftedFinger.StartPos;
      InitMousePos = liftedFinger.StartPos;
    }
  }
}

static void HandleFlicks(SDL_TouchFingerEvent const& fingerUpEvent,
                         bool tappable, TouchState const& liftedFinger) {
  using namespace std::chrono;
  using SecondsFlt = duration<float>;

  assert(fingerUpEvent.type == SDL_EVENT_FINGER_UP);

  const nanoseconds elapsedTime =
      nanoseconds(fingerUpEvent.timestamp) - liftedFinger.StartTime;
  const float elapsedSeconds = duration_cast<SecondsFlt>(elapsedTime).count();
  if (elapsedSeconds <= 0.0f) return;

  const glm::vec2 liftedWindowPos =
      TouchCoordsToWindow(fingerUpEvent.x, fingerUpEvent.y);

  const glm::vec2 deltaPos = liftedWindowPos - liftedFinger.StartWindowPos;
  const glm::vec2 deltaPosAbs = glm::abs(deltaPos);
  const glm::vec2 deltaPosPerSecond = deltaPos / elapsedSeconds;
  const glm::vec2 deltaPosPerSecondAbs = glm::abs(deltaPosPerSecond);

  const float minDistance = FlingMinDistance * Window->DpiScale;
  const float minVelocity = FlingMinVelocity * Window->DpiScale;

  if (deltaPosPerSecondAbs.x > deltaPosPerSecondAbs.y &&
      deltaPosAbs.x >= minDistance && deltaPosPerSecondAbs.x >= minVelocity) {
    if (deltaPosPerSecond.x < 0)
      TouchFlickLeft = true;
    else if (deltaPosPerSecond.x > 0)
      TouchFlickRight = true;
  }
  if (deltaPosPerSecondAbs.y > deltaPosPerSecondAbs.x &&
      deltaPosAbs.y >= minDistance && deltaPosPerSecondAbs.y >= minVelocity) {
    if (deltaPosPerSecond.y < 0)
      TouchFlickUp = true;
    else if (deltaPosPerSecond.y > 0)
      TouchFlickDown = true;
  }
}

static bool HandleKeyEvent(SDL_KeyboardEvent const* evt) {
  CurrentInputDevice = Device::Keyboard;
#if !defined(__ANDROID__) && !defined(__SWITCH__)
  // Fullscreen toggle: Alt-Enter or F11
  if (evt->down && ((evt->mod & SDL_KMOD_ALT && evt->key == SDLK_RETURN) ||
                    evt->key == SDLK_F11)) {
    Window->ToggleFullscreen();
    return true;
  }
#endif
  // On Windows, SDL sends Alt-F4 both as a quit request and as an F4 key press.
  // Only the quit request should be acted on, not whatever F4 is bound to.
  const bool isAltF4 =
      evt->scancode == SDL_SCANCODE_F4 && (evt->mod & SDL_KMOD_ALT);
  KeyboardButtonWentDown[evt->scancode] =
      (evt->down && !isAltF4 && !KeyboardButtonIsDown[evt->scancode]);
  KeyboardButtonIsDown[evt->scancode] = evt->down;
  return true;
}

bool HandleEvent(SDL_Event const* ev) {
  switch (ev->type) {
    case SDL_EVENT_GAMEPAD_ADDED: {
      SDL_GamepadDeviceEvent const* evt = &ev->gdevice;
      CurrentInputDevice = Device::Controller;
      SDL_OpenGamepad(evt->which);
      return true;
    }
    case SDL_EVENT_MOUSE_MOTION: {
      SDL_MouseMotionEvent const* evt = &ev->motion;
      CurMousePos = SDLMouseCoordsToDesign((int)evt->x, (int)evt->y);
      CurrentInputDevice = Device::Mouse;
      CursorStationaryTime = 0.0f;
      return true;
    }
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
    case SDL_EVENT_MOUSE_BUTTON_UP: {
      SDL_MouseButtonEvent const* evt = &ev->button;
      if (evt->which == SDL_TOUCH_MOUSEID) return true;
      if (!MouseButtonIsDown[evt->button] && evt->down) {
        InitMousePos = SDLMouseCoordsToDesign((int)evt->x, (int)evt->y);
      }
      CurMousePos = SDLMouseCoordsToDesign((int)evt->x, (int)evt->y);
      CurrentInputDevice = Device::Mouse;
      CursorStationaryTime = 0.0f;
      MouseButtonWentDown[evt->button] =
          (evt->down && !MouseButtonIsDown[evt->button]);
      MouseButtonIsDown[evt->button] = evt->down;
      return true;
    }
    // TODO respect direction?
    case SDL_EVENT_MOUSE_WHEEL: {
      SDL_MouseWheelEvent const* evt = &ev->wheel;
      CurrentInputDevice = Device::Mouse;
      CursorStationaryTime = 0.0f;
      MouseWheelDeltaX += evt->x;
      MouseWheelDeltaY += evt->y;
      return true;
    }
    case SDL_EVENT_KEY_DOWN:
    case SDL_EVENT_KEY_UP: {
      SDL_KeyboardEvent const* evt = &ev->key;
      return HandleKeyEvent(evt);
    }
    case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
    case SDL_EVENT_GAMEPAD_BUTTON_UP: {
      SDL_GamepadButtonEvent const* evt = &ev->gbutton;
      CurrentInputDevice = Device::Controller;
      CursorStationaryTime = CursorHideDuration;
      SDL_GamepadButton button = NormalizeFaceButton(
          evt->which, static_cast<SDL_GamepadButton>(evt->button));

      ControllerButtonWentDown[button] =
          (evt->down && !ControllerButtonIsDown[button]);
      ControllerButtonIsDown[button] = evt->down;
      return true;
    }
    case SDL_EVENT_GAMEPAD_AXIS_MOTION: {
      SDL_GamepadAxisEvent const* evt = &ev->gaxis;
      float newVal = (float)evt->value / (float)INT16_MAX;
      float newWeight = fabsf(newVal);
      float oldWeight = fabsf(ControllerAxisValue[evt->axis]);
      const bool axisIsDownLight = newWeight >= ControllerAxisLightThreshold;
      const bool axisIsDownHeavy = newWeight >= ControllerAxisHeavyThreshold;
      if (oldWeight < ControllerAxisLightThreshold && axisIsDownLight) {
        ControllerAxisWentDownLight[evt->axis] = true;
      }

      if (oldWeight < ControllerAxisHeavyThreshold && axisIsDownHeavy) {
        ControllerAxisWentDownHeavy[evt->axis] = true;
      }

      if (axisIsDownLight) {
        CurrentInputDevice = Device::Controller;
        CursorStationaryTime = CursorHideDuration;
      }

      ControllerAxisIsDownLight[evt->axis] = axisIsDownLight;
      ControllerAxisIsDownHeavy[evt->axis] = axisIsDownHeavy;
      ControllerAxisValue[evt->axis] = newVal;
      return true;
    }
    case SDL_EVENT_FINGER_MOTION: {
      SDL_TouchFingerEvent const* evt = &ev->tfinger;
      CurrentInputDevice = Device::Touch;
      int fingerCount = 0;
      TouchState* touchState = nullptr;
      for (auto& finger : CurrentFingers) {
        if (!finger.has_value()) continue;
        fingerCount++;
        if (finger->FingerId == evt->fingerID) {
          touchState = std::addressof(*finger);
          touchState->LastPos = TouchCoordsToDesign(evt->x, evt->y);
          const glm::vec2 motionWindowPos = TouchCoordsToWindow(evt->x, evt->y);
          touchState->Tappable &=
              glm::distance(touchState->StartWindowPos, motionWindowPos) <=
              MaxTapSlop * Window->DpiScale;
        }
      }
      if (CurrentPinch.has_value()) {
        ClearFlicks();
        if (CurrentFingers[0] && CurrentFingers[1]) {
          CurrentPinch->MidPoint =
              (CurrentFingers[0]->LastPos + CurrentFingers[1]->LastPos) / 2.0f;
        }
      }
      if (touchState && fingerCount == 1) {
        CurMousePos = touchState->LastPos;
      }

      return true;
    }
    case SDL_EVENT_FINGER_DOWN: {
      SDL_TouchFingerEvent const* evt = &ev->tfinger;
      CurrentInputDevice = Device::Touch;

      // More stale finger handling
      int fingerCount = 0;
      if (SDL_Finger** fingers =
              SDL_GetTouchFingers(evt->touchID, &fingerCount)) {
        SDL_free(fingers);
      }

      const auto trackedCount = std::count_if(
          CurrentFingers.begin(), CurrentFingers.end(),
          [](std::optional<TouchState> const& f) { return f.has_value(); });
      if (trackedCount >= fingerCount) {
        for (auto& finger : CurrentFingers) finger.reset();
        PendingTaps.reset();
      }

      auto freeFingerSlot =
          std::find_if(CurrentFingers.begin(), CurrentFingers.end(),
                       [](std::optional<TouchState> const& finger) {
                         return !finger.has_value();
                       });
      if (freeFingerSlot == CurrentFingers.end()) {
        return true;
      }
      const glm::vec2 startDesignPos = TouchCoordsToDesign(evt->x, evt->y);
      freeFingerSlot->emplace(TouchState{
          .FingerId = evt->fingerID,
          .StartPos = startDesignPos,
          .LastPos = startDesignPos,
          .StartWindowPos = TouchCoordsToWindow(evt->x, evt->y),
          .StartTime = std::chrono::nanoseconds(evt->timestamp),
          .Tappable = true,
          .Flickable = true,
      });
      return true;
    }
    case SDL_EVENT_FINGER_UP: {
      SDL_TouchFingerEvent const* evt = &ev->tfinger;
      CurrentInputDevice = Device::Touch;
      auto liftedFingerItr = CurrentFingers.end();
      bool tappable = true;
      bool flickable = true;
      for (auto itr = CurrentFingers.begin(); itr != CurrentFingers.end();
           ++itr) {
        if (!itr->has_value()) continue;
        if ((*itr)->FingerId == evt->fingerID) liftedFingerItr = itr;

        tappable &= (*itr)->Tappable;
        flickable &= (*itr)->Flickable;
      }
      if (liftedFingerItr != CurrentFingers.end()) {
        if (tappable)
          HandleTaps(*evt, tappable, *(*liftedFingerItr));
        else if (!tappable && flickable) {
          HandleFlicks(*evt, flickable, *(*liftedFingerItr));
        }

        ImpLog(LogLevel::Debug, LogChannel::General,
               "Touch event: tap count: {}, flick left: {}, flick right: {}, "
               "flick up: {}, flick down: {}",
               TouchTapCount, TouchFlickLeft, TouchFlickRight, TouchFlickUp,
               TouchFlickDown);

        liftedFingerItr->reset();
        // Shift all fingers after the lifted one to the left
        std::rotate(liftedFingerItr, std::next(liftedFingerItr),
                    CurrentFingers.end());

        // Avoid sudden jump when lifting finger.
        if (CurrentFingers[0].has_value() && !CurrentFingers[1].has_value()) {
          CurMousePos = CurrentFingers[0]->LastPos;
          PrevMousePos = CurMousePos;
        }
      }
      return true;
    }
    case SDL_EVENT_FINGER_CANCELED: {
      SDL_TouchFingerEvent const* evt = &ev->tfinger;
      CurrentInputDevice = Device::Touch;
      auto liftedFingerItr =
          std::find_if(CurrentFingers.begin(), CurrentFingers.end(),
                       [&](std::optional<TouchState> const& f) {
                         return f.has_value() && f->FingerId == evt->fingerID;
                       });
      if (liftedFingerItr != CurrentFingers.end()) {
        liftedFingerItr->reset();
        std::rotate(liftedFingerItr, std::next(liftedFingerItr),
                    CurrentFingers.end());
        if (CurrentFingers[0].has_value() && !CurrentFingers[1].has_value()) {
          CurMousePos = CurrentFingers[0]->LastPos;
          PrevMousePos = CurMousePos;
        }
      }
      return true;
    }
    case SDL_EVENT_PINCH_BEGIN: {
      SDL_PinchFingerEvent const* evt = &ev->pinch;
      CurrentInputDevice = Device::Touch;
      CurrentPinch.emplace(PinchState{
          .StartTime = std::chrono::nanoseconds(evt->timestamp),
      });
      return true;
    }
    case SDL_EVENT_PINCH_UPDATE: {
      SDL_PinchFingerEvent const* evt = &ev->pinch;
      CurrentInputDevice = Device::Touch;
      CurrentPinch.value().CurrentScale = evt->scale;
      CurrentPinch.value().CummulativeScale *= evt->scale;
      return true;
    }
    case SDL_EVENT_PINCH_END: {
      using namespace std::chrono;
      SDL_PinchFingerEvent const* evt = &ev->pinch;
      CurrentInputDevice = Device::Touch;
      const nanoseconds elapsedTime =
          nanoseconds(evt->timestamp) - CurrentPinch.value().StartTime;
      if (elapsedTime < PinchInMaxTime &&
          CurrentPinch->CummulativeScale <= PinchInMaxScale &&
          !NoPinchGesture) {
        TouchPinchIn = true;
      }
      CurrentPinch.reset();
      NoPinchGesture = false;
      return true;
    }
    default:
      return false;
  }
}

void ClearFlicks() {
  for (auto& finger : CurrentFingers) {
    if (!finger.has_value()) continue;
    finger->Flickable = false;
  }
}

void ClearPinchGesture() { NoPinchGesture = true; }

void ClearTouch() {
  for (auto& finger : CurrentFingers) finger.reset();
  PendingTaps.reset();
  ClearPinchGesture();
}

}  // namespace Input
}  // namespace Impacto