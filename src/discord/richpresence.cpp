#include "richpresence.h"

#include <chrono>
#include <condition_variable>
#include <ctime>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <thread>

#include "ipc.h"
#include "../game.h"
#include "../log.h"
#include "../mem.h"
#include "../userconfig.h"
#include "../util.h"
#include "../profile/discord.h"
#include "../profile/game.h"
#include "../profile/gamedefinitions.h"
#include "../profile/scriptvars.h"

namespace Impacto::Discord {

using namespace std::chrono_literals;
using namespace Impacto::Profile::ScriptVars;
using Clock = std::chrono::steady_clock;

constexpr auto PollInterval = 500ms;
constexpr auto SendInterval = 5s;
constexpr auto ReconnectInterval = 15s;
constexpr size_t MaxTextSize = 128;

struct Activity {
  std::string Name;
  std::string Details;
  std::string Image;
  int64_t StartTime = 0;

  bool operator==(Activity const&) const = default;
};

static std::string TruncateUtf8(std::string text) {
  if (text.size() <= MaxTextSize) return text;

  size_t end = MaxTextSize;
  while (end > 0 && (static_cast<uint8_t>(text[end]) & 0xC0) == 0x80) end--;
  text.resize(end);
  return text;
}

static std::string JsonString(const std::string_view text) {
  std::string result = "\"";
  for (const char c : text) {
    if (c == '"' || c == '\\') {
      result += '\\';
      result += c;
    } else if (static_cast<uint8_t>(c) < 0x20) {
      result += fmt::format("\\u{:04x}", static_cast<uint8_t>(c));
    } else {
      result += c;
    }
  }
  result += '"';
  return result;
}

static std::string SerializeActivity(Activity const& activity,
                                     const uint32_t nonce) {
  const std::string name = JsonString(activity.Name);
  return fmt::format(
      R"({{"cmd":"SET_ACTIVITY","nonce":"{}","args":{{"pid":{},"activity":{{)"
      R"("type":0,"status_display_type":0,"name":{},"details":{},)"
      R"("timestamps":{{"start":{}}},)"
      R"("assets":{{"large_image":{},"large_text":{}}}}}}}}})",
      nonce, IpcConnection::GetProcessId(), name, JsonString(activity.Details),
      activity.StartTime, JsonString(activity.Image), name);
}

class Client {
 public:
  ~Client() { Stop(); }

  void Start(std::string applicationId) {
    if (Worker.joinable()) return;
    ApplicationId = std::move(applicationId);
    Stopping = false;
    Worker = std::thread([this] { Run(); });
  }

  void SetActivity(std::optional<Activity> activity) {
    std::lock_guard lock(Mutex);
    Wanted = std::move(activity);
  }

  void Stop() {
    if (!Worker.joinable()) return;
    {
      std::lock_guard lock(Mutex);
      Stopping = true;
    }
    Signal.notify_all();
    Worker.join();
  }

 private:
  void Run() {
    std::unique_lock lock(Mutex);
    while (!Stopping) {
      const std::optional<Activity> wanted = Wanted;
      lock.unlock();

      if (wanted) {
        Process(*wanted);
      } else {
        Reset();
      }

      lock.lock();
      Signal.wait_for(lock, PollInterval, [this] { return Stopping; });
    }
    Reset();
  }

  void Reset() {
    Connection.Disconnect();
    Ready = false;
    Sent.reset();
  }

  void Process(Activity const& wanted) {
    const Clock::time_point now = Clock::now();

    if (!Connection.IsConnected()) {
      if (now < NextConnect) return;
      NextConnect = now + ReconnectInterval;

      if (!Connection.Connect()) return;
      const std::string handshake =
          fmt::format(R"({{"v":1,"client_id":{}}})", JsonString(ApplicationId));
      if (!Connection.Send(Opcode::Handshake, handshake)) Reset();
      return;
    }

    if (!HandleMessages()) {
      Reset();
      return;
    }

    if (!Ready || Sent == wanted || now < NextSend) return;
    NextSend = now + SendInterval;

    if (Connection.Send(Opcode::Frame, SerializeActivity(wanted, ++Nonce))) {
      Sent = wanted;
    } else {
      Reset();
    }
  }

  bool HandleMessages() {
    if (!Connection.Receive()) return false;

    while (const std::optional<Message> message = Connection.NextMessage()) {
      switch (message->Op) {
        case Opcode::Frame:
          Ready = true;
          if (message->Payload.find(R"("evt":"ERROR")") != std::string::npos) {
            ImpLog(LogLevel::Warning, LogChannel::General,
                   "Discord rejected activity: {:s}\n", message->Payload);
          }
          break;
        case Opcode::Ping:
          if (!Connection.Send(Opcode::Pong, message->Payload)) return false;
          break;
        case Opcode::Close:
          ImpLog(LogLevel::Warning, LogChannel::General,
                 "Discord closed the connection: {:s}\n", message->Payload);
          return false;
        default:
          break;
      }
    }
    return true;
  }

  std::string ApplicationId;
  std::thread Worker;
  std::mutex Mutex;
  std::condition_variable Signal;
  bool Stopping = false;
  std::optional<Activity> Wanted;

  IpcConnection Connection;
  bool Ready = false;
  std::optional<Activity> Sent;
  uint32_t Nonce = 0;
  Clock::time_point NextConnect{};
  Clock::time_point NextSend{};
};

static Client Instance;
static bool Active = false;
static bool Changed = true;
static bool Enabled = false;
static bool InGame = false;
static int64_t StartTime = 0;
static std::string Scene;

static bool IsInGame() {
  return (+Profile::Game::GameFeatures & +GameFeature::Sc3VirtualMachine) &&
         (ScrWork[SW_GAMESTATE] & 1);
}

static std::string GetDetails() {
  if (!InGame) return Profile::Discord::MenuText;
  if (Scene.empty()) return Profile::Discord::GameText;
  return Profile::Discord::SceneNames.at(Scene);
}

static Activity GetActivity() {
  std::string const& gameKey = UserConfig::GetActiveGame();
  auto const& gameDef = Profile::GameDefinitions.at(gameKey);

  return Activity{
      .Name = TruncateUtf8(Profile::Game::WindowName),
      .Details = TruncateUtf8(GetDetails()),
      .Image = gameDef.DiscordImage.empty()
                   ? gameDef.IconGameKey.value_or(gameKey)
                   : gameDef.DiscordImage,
      .StartTime = StartTime,
  };
}

void Init() {
  if (Active || Profile::DiscordApplicationId.empty()) return;

  Active = true;
  StartTime = static_cast<int64_t>(std::time(nullptr));
  Instance.Start(Profile::DiscordApplicationId);
}

void OnScriptLoad(std::string_view fileName) {
  if (const size_t slash = fileName.find_last_of("/\\");
      slash != std::string_view::npos) {
    fileName.remove_prefix(slash + 1);
  }
  const std::string_view name = fileName.substr(0, fileName.find_last_of('.'));
  if (name == Scene || !Profile::Discord::SceneNames.contains(name)) return;

  Scene = name;
  Changed = true;
  ImpLog(LogLevel::Info, LogChannel::General, "Entered scene {:s}\n", Scene);
}

void Update() {
  if (!Active) return;

  const bool enabled = UserConfig::CommonSettings.DiscordRichPresence;
  const bool inGame = IsInGame();
  if (!Changed && enabled == Enabled && inGame == InGame) return;

  Changed = false;
  Enabled = enabled;
  InGame = inGame;
  if (enabled) {
    Instance.SetActivity(GetActivity());
  } else {
    Instance.SetActivity(std::nullopt);
  }
}

void Shutdown() {
  Active = false;
  Instance.Stop();
}

}  // namespace Impacto::Discord
