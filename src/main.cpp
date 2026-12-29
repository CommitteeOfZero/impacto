#include "impacto.h"
#include <SDL3/SDL_main.h>

#include <ranges>
#include <fmt/format.h>
#include <fmt/ranges.h>

#ifdef EMSCRIPTEN
#include <emscripten.h>
#endif

#include "log.h"
#include "game.h"
#include "util.h"

#include "profile/profile.h"
#include "userconfig.h"
#include "io/physicalfilestream.h"
#include "io/filemeta.h"
#include "tester/tester.h"

#ifndef IMPACTO_DISABLE_IMGUI
#include "overlay/updater.h"
#include "overlay/notification/toastnotification.h"
#endif

#ifndef IMPACTO_DISABLE_DISCORD
#include "discord/richpresence.h"
#endif

using namespace Impacto;

static uint64_t t;
static float TickDeltaTime() {
  // TODO: Better FPS lock
  uint64_t t2 = SDL_GetPerformanceCounter();
  float dt = (float)(t2 - t) / (float)SDL_GetPerformanceFrequency();
  t = t2;
  return std::min(dt, 1.0f);
}

std::optional<float> GetNextFrameDt(std::optional<uint16_t> maxFPS, float dt) {
  static int previousMaxFPS = -1;
  static float elapsed = 0.0f;
  static float renderTimeAccumulator = 0.0f;

  if (const int currentMaxFPS = static_cast<int>(maxFPS.value_or(0));
      currentMaxFPS != previousMaxFPS) {
    previousMaxFPS = currentMaxFPS;
    elapsed = 0.0f;
    renderTimeAccumulator = 0.0f;
  }

  if (!maxFPS) {
    elapsed = 0.0f;
    return dt;
  }

  elapsed += dt;
  renderTimeAccumulator += dt;

  const float interval = 1.0f / static_cast<float>(*maxFPS);
  if (renderTimeAccumulator < interval) return std::nullopt;

  renderTimeAccumulator = std::fmod(renderTimeAccumulator, interval);
  const auto frameDt = elapsed;
  elapsed = 0;
  return frameDt;
}

void PaceLoop(std::optional<int> maxFPS, uint64_t frameStart) {
  static uint64_t frameDeadline = 0;
  static uint64_t previousRate = 0;

  if (!maxFPS) {
    frameDeadline = 0;
    previousRate = 0;
    return;
  }

  // System should be updated at 60 Hz, it's the minimal target FPS for sleep
  const uint64_t rate = std::max<uint64_t>(60, *maxFPS);
  const uint64_t frequency = SDL_GetPerformanceFrequency();
  const uint64_t framePeriod = frequency / rate;

  if (rate != previousRate) {
    frameDeadline = frameStart;
    previousRate = rate;
  }
  frameDeadline += framePeriod;

  const uint64_t now = SDL_GetPerformanceCounter();
  if (frameDeadline > now) {
    SDL_DelayPrecise((frameDeadline - now) * SDL_NS_PER_SECOND / frequency);
  } else if (now - frameDeadline >= framePeriod) {
    // late by at least a frame
    frameDeadline = now;
  }
}

void GameLoop() {
  const uint64_t frameStart = SDL_GetPerformanceCounter();
  const float dt = Tester::FixedDt.value_or(TickDeltaTime());

  Game::UpdateSystem(dt);

  const std::optional<uint16_t> maxFPS = UserConfig::GetEffectiveMaxFPS();

  if (const auto frameDt = GetNextFrameDt(maxFPS, dt)) {
    Game::Update(*frameDt);
    Game::Render();
    Tester::Update(*frameDt);
  }

#ifndef IMPACTO_DISABLE_DISCORD
  Discord::Update();
#endif

  PaceLoop(maxFPS, frameStart);
}

void LauncherLoop() {
  float dt = TickDeltaTime();
  Game::LauncherUpdate(dt);
  Game::LauncherRender();
}

#ifdef EMSCRIPTEN
extern "C" void EMSCRIPTEN_KEEPALIVE StartGame() {
  t = SDL_GetPerformanceCounter();
  emscripten_set_main_loop(GameLoop, -1, 0);
}
#endif

template <typename T>
concept is_arg_handler =
    std::invocable<T> || std::invocable<T, std::string_view>;

static void HandleArguments(std::vector<std::string_view> args) {
  for (size_t i = 0; i < args.size(); ++i) {
    std::string_view arg = args[i];

    auto handleArgInput = [&](std::ranges::range auto supportedArgs,
                              is_arg_handler auto action) {
      if (std::find(std::begin(supportedArgs), std::end(supportedArgs), arg) !=
          std::end(supportedArgs)) {
        if constexpr (std::invocable<decltype(action), std::string_view>) {
          if (++i >= args.size()) {
            ImpLog(LogLevel::Fatal, LogChannel::General,
                   "Invalid number of arguments");
            exit(1);
          }
          std::string_view input = args[i];
          if (input[0] == '-') {
            ImpLog(LogLevel::Fatal, LogChannel::General,
                   "Missing parameter for {}", arg);
            exit(1);
          }
          action(input);
        } else if constexpr (std::invocable<decltype(action)>) {
          action();
        }
        return true;
      }
      return false;
    };
    using std::literals::string_view_literals::operator""sv;
    constexpr auto make_handler =
        [](is_arg_handler auto fn,
           std::convertible_to<std::string_view> auto... strs) {
          return std::pair{std::to_array<std::string_view>({strs...}), fn};
        };

    const auto argHandlers = std::tuple{
        make_handler(
            [&](std::string_view input) {
              Impacto::UserConfig::LogConfigOverrides.LogFile =
                  std::string(input);
              LogInitFile();
            },
            "-lf", "--logfile"),
        make_handler(
            [&](std::string_view input) {
              std::optional<Impacto::LogChannel> logChannelOpt =
                  StringToChannel(input);
              if (!logChannelOpt) {
                ImpLog(LogLevel::Fatal, LogChannel::General,
                       "Invalid log channel \"{}\", expected one of {}, All!\n",
                       input,
                       fmt::join(magic_enum::enum_names<Impacto::LogChannel>(),
                                 ", "));
                exit(1);
              };
              auto& logChannelsOverride =
                  Impacto::UserConfig::LogConfigOverrides.LogChannels;
              if (!logChannelsOverride.has_value() ||
                  *logChannelOpt == LogChannel::None) {
                logChannelsOverride = *logChannelOpt;
              } else {
                *logChannelsOverride |= *logChannelOpt;
              }
            },
            "-lc", "--logchannel"),
        make_handler(
            [&](std::string_view input) {
              auto logLevelOpt =
                  magic_enum::enum_cast<Impacto::LogLevel>(input);
              if (!logLevelOpt) {
                ImpLog(LogLevel::Fatal, LogChannel::General,
                       "Invalid log level \"{}\", expected one of {}!\n", input,
                       magic_enum::enum_names<Impacto::LogLevel>());
                exit(1);
              }
              Impacto::UserConfig::LogConfigOverrides.LogLvl = *logLevelOpt;
            },
            "-ll", "--loglevel"),

        make_handler(
            [&](std::string_view input) {
              UserConfig::SetActiveGame(std::string(input));
            },
            "-g", "--game"),
        make_handler(
            [&](std::string_view input) {
              UserConfig::PatchProfileOverride = input;
            },
            "-p", "--patch"),
        make_handler(
            [&](std::string_view input) { Profile::BasePathsPath = input; },
            "-bp", "--basepathspath"),
        make_handler(
            [&](std::string_view input) {
              Profile::GameDefinitionsPath = input;
            },
            "-gc", "--gamedefinitionspath"),
        make_handler(
            [&](std::string_view input) { UserConfig::UserConfigPath = input; },
            "-uc", "--userconfigpath"),
        make_handler(
            [&](std::string_view input) {
              Tester::TestScript = std::string(input);
            },
            "-ts", "--testscript"),
    };

    std::apply(
        [&](auto&&... h) {
          return ((handleArgInput(h.first, h.second)) || ...);
        },
        argHandlers);
  }
};

#ifndef IMPACTO_DISABLE_IMGUI
static void CheckForUpdates() {
  if (!magic_enum::enum_flags_test(
          UserConfig::CommonSettings.EnabledNotifications,
          Overlay::NotificationType::Updates)) {
    return;
  }

  std::thread([]() {
    Overlay::CheckUpdateProcess checkUpdateProcess;
    checkUpdateProcess.StartCheckUpdate();

    std::optional<Overlay::CheckUpdateProcess::UpdateCheckResult> result;
    while (!result.has_value()) {
      SDL_Delay(100);
      result = checkUpdateProcess.CheckUpdateStatus();
    }

    if (*result ==
        Overlay::CheckUpdateProcess::UpdateCheckResult::UpdatesAvailable) {
      Overlay::ToastNotificationHandlerInst.Push(
          std::make_unique<Overlay::TextToastNotification>(
              "There is an update available.", Overlay::OverlayTab::About));
    }
  }).detach();
}

static void ShowOverlayHint() {
  if (!magic_enum::enum_flags_test(
          UserConfig::CommonSettings.EnabledNotifications,
          Overlay::NotificationType::Hints)) {
    return;
  }

  Overlay::ToastNotificationHandlerInst.Push(
      std::make_unique<Overlay::TextToastNotification>(
          std::array<std::string_view, 2>{
              "Press Shift+0, L3, or tap with three fingers",
              "to open the Impacto overlay."},
          Overlay::OverlayTab::Settings));
}
#endif

int main(int argc, char* argv[]) {
#ifdef EMSCRIPTEN
  EM_ASM(OnGameLoadStart(););
#endif
#ifdef _WIN32
  if (AttachConsole(ATTACH_PARENT_PROCESS)) {
    FILE* fDummy;
    freopen_s(&fDummy, "CONOUT$", "w", stdout);
    freopen_s(&fDummy, "CONOUT$", "w", stderr);
    freopen_s(&fDummy, "CONIN$", "r", stdin);
  }
#endif

#if defined(__ANDROID__)
  if (const char* const basePath = SDL_GetAndroidInternalStoragePath())
    std::filesystem::current_path(basePath);
#elif !defined(__SWITCH__)
  // On Switch SDL_GetBasePath is "romfs:/" which we obviously don't want.
  // Homebrew loader correctly sets cwd to the nro directory so it's useless
  // anyway.
  if (const char* const basePath = SDL_GetBasePath())
    std::filesystem::current_path(basePath);
#endif

  std::string profilePath;
  LogInit();

  std::vector<std::string_view> arguments;
  for (int i = 1; i < argc; ++i) {
    arguments.push_back(argv[i]);
  }

  HandleArguments(arguments);
  if (arguments.empty() && Io::PathExists("args.txt") == IoError_OK) {
    Io::Stream* stream;
    IoError err = Io::PhysicalFileStream::Create("args.txt", &stream);
    if (err == IoError_OK) {
      std::string fileContents(stream->Meta.Size, '\0');
      stream->Read(fileContents.data(), stream->Meta.Size);
      arguments.clear();
      for (auto&& part : std::views::split(fileContents, ' ')) {
        arguments.emplace_back(
            std::string_view(&*part.begin(), std::ranges::distance(part)));
      }
      HandleArguments(arguments);
      delete stream;
    }
  }

#ifdef EMSCRIPTEN
  // Emscripten's EGL requests a window framebuffer with antialiasing by default
  // (as WebGL does)
  // Emscripten's SDL port fails to change this even with MSAA set to 0 in the
  // context parameters
  EM_ASM(EGL.antialias = false;);
#endif
  try {
    Profile::Init();
    Profile::Configure();
    Game::Init();

#ifdef EMSCRIPTEN
    EM_ASM(OnGameLoaded(););
#else
    t = SDL_GetPerformanceCounter();

    while (!Game::ShouldQuit && UserConfig::GetActiveGame().empty()) {
      LauncherLoop();
    }

    if (!Game::ShouldQuit) {
      Game::InitGameProfile();

#ifndef IMPACTO_DISABLE_DISCORD
      Discord::Init();
#endif

      if (!Tester::TestScript.empty()) {
        Tester::Init();
      }

#ifndef IMPACTO_DISABLE_IMGUI
      ShowOverlayHint();
      CheckForUpdates();
#endif
    }
    t = SDL_GetPerformanceCounter();
    while (!Game::ShouldQuit) {
      GameLoop();
    }

    ImpLog(LogLevel::Info, LogChannel::General, "Bye!\n");

#ifndef IMPACTO_DISABLE_DISCORD
    Discord::Shutdown();
#endif

    Game::Shutdown();
#endif
  } catch (std::exception const& e) {
    ImpLog(LogLevel::Fatal, LogChannel::General,
           "Fatal error occured: {}, exiting!\n", e.what());
    exit(1);
  } catch (...) {
    ImpLog(LogLevel::Fatal, LogChannel::General,
           "Unknown error occured, exiting!\n");
    exit(1);
  }
  return 0;
}
