#pragma once

#include "impacto.h"

#include <SDL3/SDL_events.h>
#include <magic_enum/magic_enum.hpp>

namespace Impacto {
namespace DebugMenu {

inline bool DebugMenuShown = false;

// This is only for debug info
enum class ThreadGroupType : uint8_t {
  Root = 0x0,
  System = 0x1,
  GameSys = 0x2,
  GameSys2 = 0x3,
  GameSys3 = 0x4,
  Script = 0x5,
  Script2 = 0x6,
  Script3 = 0x7,
  Script4 = 0x8,
  None = 0xFF,
};
bool HandleShowEvent(SDL_Event const& event);
void Show();
void ShowDockableArea();
void ShowSingleWindow();
void ShowScriptVariablesEditor();
void ShowScriptDebugger();
void ShowObjects();

}  // namespace DebugMenu
}  // namespace Impacto
