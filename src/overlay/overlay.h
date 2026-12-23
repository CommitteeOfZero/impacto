#pragma once

#include <SDL3/SDL_events.h>

#include <optional>

namespace Impacto::Overlay {

enum class OverlayTab : int8_t {
  Settings,
  Enhancements,
  Achievements,
  Help,
  About,
};

inline bool OverlayShown = false;
inline std::optional<OverlayTab> RequestedTab = OverlayTab::Settings;

void Init();
bool HandleToggleEvent(SDL_Event const& event);
void CheckShowInputs();
void Show();

}  // namespace Impacto::Overlay
