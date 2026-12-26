#pragma once

#include "impacto.h"
#include "vm/vm.h"
#include "io/vfs.h"
#include "renderer/renderer.h"
#include <magic_enum/magic_enum.hpp>

#include <string>

namespace Impacto {

enum class GameFeature : int {
  DebugMenu = (1 << 0),
  Scene3D = (1 << 1),
  ModelViewer = (1 << 2),
  Sc3VirtualMachine = (1 << 3),
  Renderer2D = (1 << 4),
  Input = (1 << 5),
  Audio = (1 << 6),
  CharacterViewer = (1 << 7),
  Video = (1 << 8),
  Subtitles = (1 << 9),
  DebugMenuMultiViewport = (1 << 10),
  Achievements = (1 << 11),
  Overlay = (1 << 12),
  ControllerSpeaker = (1 << 13),
};

namespace Game {

enum class DrawComponentType : uint8_t {
  Text = 0x0,
  Main = 0x1,
  ExtrasScenes = 0x2,
  Mask = 0x3,
  SystemText = 0x3,
  SaveMenu = 0x4,
  SaveMenu05 = 0x5,
  SystemIcons = 0x6,
  TitleMenu = 0x7,
  Option = 0x9,
  SystemMenu = 0xA,
  SystemMessage = 0xB,
  PlayData = 0xC,
  Album = 0xD,
  ExtrasMusicMode = 0xE,
  DictionaryMode = 0xF,
  ExtrasMovieMode = 0x10,
  ExtrasActorsVoice = 0x11,
  SaveIcon = 0x12,
  GlobalSystemMessage = 0x15,
  InstallInfo = 0x16,
  SystemMessage17 = 0x17,
  DebugEditor = 0x1E,
  None = 0xFF,
};

void Init();
void InitGameProfile();
void Shutdown();

void UpdateSystem(float dt);
void Update(float dt);
void Render();

void LauncherUpdate(float dt);
void LauncherRender();

inline DrawComponentType DrawComponents[Vm::MaxThreads];

inline bool ShouldQuit = false;
inline uint32_t SessionPlayTimeSeconds = 0;
inline float VmFrequency = 0.0f;

}  // namespace Game

}  // namespace Impacto

template <>
struct magic_enum::customize::enum_range<Impacto::GameFeature> {
  static constexpr bool is_flags = true;
};

template <>
struct magic_enum::customize::enum_range<Impacto::Game::DrawComponentType> {
  static constexpr int min = 0;
  static constexpr int max = 0xff;
};