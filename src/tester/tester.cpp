#include "tester.h"

#include <minilua/minilua.h>
#include <magic_enum/magic_enum.hpp>

#include "../renderer/renderer.h"
#include "../inputsystem.h"
#include "../spritesheet.h"
#include "../log.h"
#include "../game.h"
#include "../mem.h"

static lua_State* LuaState;
static lua_State* CoroutineState;
static int WaitFrames = 0;
static float WaitTime = 0.0f;
static bool ExitOnCompletion = false;

struct ScreenshotData {
  std::string Path;
  glm::ivec2 Dimensions;
  std::vector<uint8_t> ImgBuf;
};
static std::vector<ScreenshotData> ScreenshotsQueue;

namespace Impacto::Tester {
static void InputKey(Input::KeyboardScanCode scancode, bool down) {
  SDL_Event ev{};
  ev.type = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
  ev.key.scancode = scancode;
  ev.key.key = SDL_GetKeyFromScancode(scancode, SDL_KMOD_NONE, false);
  ev.key.down = down;
  SDL_PushEvent(&ev);
}

static void InputControllerButton(Input::ControllerButton button, bool down) {
  SDL_Event ev{};
  ev.type = down ? SDL_EVENT_GAMEPAD_BUTTON_DOWN : SDL_EVENT_GAMEPAD_BUTTON_UP;
  ev.gbutton.button = static_cast<Uint8>(button);
  ev.gbutton.down = down;
  SDL_PushEvent(&ev);
}

static void InputControllerAxis(Input::ControllerAxis axis, float val) {
  int16_t convertedVal =
      static_cast<Sint16>(std::clamp(val, -1.0f, 1.0f) * SDL_MAX_SINT16);

  SDL_Event ev{};
  ev.type = SDL_EVENT_GAMEPAD_AXIS_MOTION;
  ev.gaxis.axis = static_cast<Uint8>(axis);
  ev.gaxis.value = convertedVal;
  SDL_PushEvent(&ev);
}

static void InputMouseMove(float x, float y) {
  SDL_Event ev{};
  ev.type = SDL_EVENT_MOUSE_MOTION;
  ev.motion.x = x;
  ev.motion.y = y;
  SDL_PushEvent(&ev);
}

static void InputMouseClick(uint32_t buttonId, bool down, float x, float y) {
  SDL_Event ev{};
  ev.type = down ? SDL_EVENT_MOUSE_BUTTON_DOWN : SDL_EVENT_MOUSE_BUTTON_UP;
  ev.button.button = static_cast<Uint8>(buttonId);
  ev.button.down = down;
  ev.button.x = x;
  ev.button.y = y;
  SDL_PushEvent(&ev);
}

static void InputMouseWheel(float x, float y) {
  SDL_Event ev{};
  ev.type = SDL_EVENT_MOUSE_WHEEL;
  ev.wheel.x = x;
  ev.wheel.y = y;
  SDL_PushEvent(&ev);
}

static int LuaInputKeyboard(lua_State* ctx) {
  auto key = luaL_checkstring(ctx, 1);
  bool isDown = lua_toboolean(ctx, 2);

  auto scanCode = magic_enum::enum_cast<Input::KeyboardScanCode>(key);
  if (scanCode.has_value()) {
    InputKey(*scanCode, isDown);
  }

  return 0;
}

static int LuaInputControllerButton(lua_State* ctx) {
  auto str = luaL_checkstring(ctx, 1);
  bool isDown = lua_toboolean(ctx, 2);

  auto btn = magic_enum::enum_cast<Input::ControllerButton>(str);
  if (btn.has_value()) {
    InputControllerButton(*btn, isDown);
  }

  return 0;
}

static int LuaInputControllerAxis(lua_State* ctx) {
  auto str = luaL_checkstring(ctx, 1);
  float value = static_cast<float>(luaL_checknumber(ctx, 2));

  auto axis = magic_enum::enum_cast<Input::ControllerAxis>(str);
  if (axis.has_value()) {
    InputControllerAxis(*axis, value);
  }

  return 0;
}

static int LuaInputMouseMove(lua_State* ctx) {
  auto x = static_cast<float>(luaL_checknumber(ctx, 1));
  auto y = static_cast<float>(luaL_checknumber(ctx, 2));

  InputMouseMove(x, y);

  return 0;
}

static int LuaInputMouseClick(lua_State* ctx) {
  auto btn = static_cast<uint32_t>(luaL_checkinteger(ctx, 1));
  bool isDown = lua_toboolean(ctx, 2);
  auto x = static_cast<float>(luaL_checknumber(ctx, 3));
  auto y = static_cast<float>(luaL_checknumber(ctx, 4));

  InputMouseClick(btn, isDown, x, y);

  return 0;
}

static int LuaInputMouseWheel(lua_State* ctx) {
  auto x = static_cast<float>(luaL_checknumber(ctx, 1));
  auto y = static_cast<float>(luaL_checknumber(ctx, 2));

  InputMouseWheel(x, y);

  return 0;
}

static int LuaWaitFrames(lua_State* ctx) {
  WaitFrames = std::max(1, static_cast<int>(luaL_checkinteger(ctx, 1)));
  return lua_yield(ctx, 0);
}

static int LuaWaitTime(lua_State* ctx) {
  WaitTime = static_cast<float>(luaL_checknumber(ctx, 1));
  return lua_yield(ctx, 0);
}

static int LuaShouldEnd(lua_State* ctx) {
  ExitOnCompletion = lua_toboolean(ctx, 1);
  return 0;
}

static int LuaSetFixedDt(lua_State* ctx) {
  if (lua_isnil(ctx, 1)) {
    FixedDt.reset();
  } else {
    FixedDt = static_cast<float>(luaL_checknumber(ctx, 1));
  }
  return 0;
}

static int ScreenshotImage(lua_State* ctx) {
  auto imgPathStr = luaL_checkstring(ctx, 1);
  bool isBmp = false;
  // Needs to run desructors in case an error is raised;
  {
    std::filesystem::path imgPath(imgPathStr);
    std::string ext = imgPath.extension().string();
    MakeLowerCase(ext);
    isBmp = (ext == ".bmp");
  }
  if (!isBmp) {
    luaL_error(ctx, "Screenshot path needs to be .bmp");
    return 0;
  }

  Sprite sprite;
  Renderer->CaptureScreencap(sprite);
  auto imgBuffer = Renderer->GetSpriteSheetImage(sprite.Sheet);
  ScreenshotsQueue.push_back(
      ScreenshotData{.Path = std::string(imgPathStr),
                     .Dimensions = {static_cast<int>(sprite.ScaledWidth()),
                                    static_cast<int>(sprite.ScaledHeight())},
                     .ImgBuf = std::move(imgBuffer)});
  Renderer->FreeTexture(sprite.Sheet.Texture);
  return 0;
}

static int FlushScreenshots(lua_State*) {
  for (auto& screenshot : ScreenshotsQueue) {
    SDL_Surface* surf =
        SDL_CreateSurfaceFrom(screenshot.Dimensions.x, screenshot.Dimensions.y,
                              SDL_PIXELFORMAT_RGBA32, screenshot.ImgBuf.data(),
                              screenshot.Dimensions.x * 4);
    SDL_SaveBMP(surf, screenshot.Path.c_str());
    SDL_DestroySurface(surf);
  }
  ScreenshotsQueue.clear();

  return 0;
}

static int LuaGetScrWork(lua_State* ctx) {
  auto id = luaL_checkinteger(ctx, 1);
  if (id < 0 || id >= static_cast<lua_Integer>(std::size(ScrWork))) {
    return luaL_error(ctx, "ScrWork index %lld is invalid", id);
  }
  lua_pushinteger(ctx, ScrWork[id]);
  return 1;
}

static int LuaSetScrWork(lua_State* ctx) {
  auto id = luaL_checkinteger(ctx, 1);
  auto value = static_cast<int>(luaL_checkinteger(ctx, 2));

  if (id < 0 || id >= static_cast<lua_Integer>(std::size(ScrWork))) {
    return luaL_error(ctx, "ScrWork index %lld is invalid", id);
  }
  ScrWork[id] = value;
  return 0;
}

static int LuaSetFlag(lua_State* ctx) {
  auto id = luaL_checkinteger(ctx, 1);
  auto value = static_cast<uint32_t>(luaL_checkinteger(ctx, 2));
  if (id < 0 || (id >> 3) >= static_cast<lua_Integer>(std::size(FlagWork))) {
    return luaL_error(ctx, "Flag index %lld is invalid", id);
  }
  SetFlag(static_cast<uint32_t>(id), value);
  return 0;
}

static int LuaGetFlag(lua_State* ctx) {
  auto id = luaL_checkinteger(ctx, 1);
  if (id < 0 || (id >> 3) >= static_cast<lua_Integer>(std::size(FlagWork))) {
    return luaL_error(ctx, "Flag index %lld is invalid", id);
  }
  lua_pushinteger(ctx, GetFlag(static_cast<uint32_t>(id)));
  return 1;
}

static int LuaPrint(lua_State* ctx) {
  ImpLog(LogLevel::Info, LogChannel::Tester, "Lua: {:s}\n",
         lua_tostring(ctx, 1));
  return 0;
}

void Init() {
  LuaState = luaL_newstate();
  // Set up API
  luaL_openlibs(LuaState);

  lua_pushcfunction(LuaState, LuaPrint);
  lua_setglobal(LuaState, "print");

  lua_pushcfunction(LuaState, LuaSetFixedDt);
  lua_setglobal(LuaState, "set_fixed_dt");

  lua_pushcfunction(LuaState, ScreenshotImage);
  lua_setglobal(LuaState, "screenshot");

  lua_pushcfunction(LuaState, FlushScreenshots);
  lua_setglobal(LuaState, "flush_screenshots");

  lua_pushcfunction(LuaState, LuaInputControllerButton);
  lua_setglobal(LuaState, "input_controller_button");

  lua_pushcfunction(LuaState, LuaInputControllerAxis);
  lua_setglobal(LuaState, "input_controller_axis");

  lua_pushcfunction(LuaState, LuaInputKeyboard);
  lua_setglobal(LuaState, "input_keyboard");

  lua_pushcfunction(LuaState, LuaInputMouseMove);
  lua_setglobal(LuaState, "input_mouse_move");

  lua_pushcfunction(LuaState, LuaInputMouseClick);
  lua_setglobal(LuaState, "input_mouse_click");

  lua_pushcfunction(LuaState, LuaInputMouseWheel);
  lua_setglobal(LuaState, "input_mouse_wheel");

  lua_pushcfunction(LuaState, LuaWaitFrames);
  lua_setglobal(LuaState, "wait_frames");

  lua_pushcfunction(LuaState, LuaWaitTime);
  lua_setglobal(LuaState, "wait_time");

  lua_pushcfunction(LuaState, LuaShouldEnd);
  lua_setglobal(LuaState, "should_end");

  lua_pushcfunction(LuaState, LuaGetFlag);
  lua_setglobal(LuaState, "get_flag");

  lua_pushcfunction(LuaState, LuaSetFlag);
  lua_setglobal(LuaState, "set_flag");

  lua_pushcfunction(LuaState, LuaGetScrWork);
  lua_setglobal(LuaState, "get_scrwork");

  lua_pushcfunction(LuaState, LuaSetScrWork);
  lua_setglobal(LuaState, "set_scrwork");

  CoroutineState = lua_newthread(LuaState);

  if (luaL_loadfile(CoroutineState, TestScript.c_str())) {
    ImpLog(LogLevel::Fatal, LogChannel::Profile,
           "Lua test compile error: {:s}\n", lua_tostring(CoroutineState, -1));
    lua_close(LuaState);
    exit(1);
  }
}

void Shutdown() {
  lua_close(LuaState);
  LuaState = nullptr;
  CoroutineState = nullptr;
  FixedDt = std::nullopt;
}

void Update(float dt) {
  if (!LuaState || !CoroutineState) return;

  if (WaitFrames > 0) WaitFrames--;
  if (WaitFrames != 0) return;

  WaitTime = std::max(0.0f, WaitTime - dt);
  if (WaitTime != 0) return;

  int nresults = 0;
  const int result = lua_resume(CoroutineState, nullptr, 0, &nresults);
  if (result == LUA_OK) {
    if (ExitOnCompletion) Game::ShouldQuit = true;
    CoroutineState = nullptr;
    Shutdown();
  } else if (result != LUA_YIELD) {
    ImpLog(LogLevel::Fatal, LogChannel::Profile,
           "Lua test execute error: {:s}\n", lua_tostring(CoroutineState, -1));
    lua_close(LuaState);
    exit(1);
  }
}
}  // namespace Impacto::Tester
