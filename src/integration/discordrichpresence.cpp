#include "discordrichpresence.h"

#include <charconv>
#include <chrono>
#include <filesystem>
#include <optional>
#include <string>

#include <discordpp.h>

#include "../game.h"
#include "../log.h"
#include "../mem.h"
#include "../userconfig.h"
#include "../util.h"
#include "../profile/discord.h"
#include "../profile/game.h"
#include "../profile/scriptvars.h"

namespace Impacto::Discord {

using namespace std::chrono_literals;
using namespace Impacto::Profile::ScriptVars;
using Clock = std::chrono::steady_clock;

constexpr auto RefreshInterval = 15s;

struct State {
  uint64_t ApplicationId = 0;
  std::optional<discordpp::Client> Client;
  discordpp::Activity Activity;
  std::string Scene;
  Clock::time_point NextRefresh;
};

static std::optional<State> CurrentState;

static bool IsInGame() {
  return (+Profile::Game::GameFeatures & +GameFeature::Sc3VirtualMachine) &&
         (ScrWork[SW_GAMESTATE] & 1);
}

static std::string const& GetDetails(std::string const& scene) {
  if (!IsInGame()) return Profile::Discord::MenuText;
  if (scene.empty()) return Profile::Discord::GameText;
  return Profile::Discord::SceneNames.at(scene);
}

static discordpp::Activity CreateActivity(
    std::chrono::system_clock::time_point startTime) {
  discordpp::ActivityAssets assets;
  assets.SetLargeImage(Profile::Discord::Image);
  assets.SetLargeText(Profile::Game::WindowName);

  discordpp::ActivityTimestamps timestamps;
  timestamps.SetStart(std::chrono::duration_cast<std::chrono::milliseconds>(
                          startTime.time_since_epoch())
                          .count());

  discordpp::Activity activity;
  activity.SetType(discordpp::ActivityTypes::Playing);
  activity.SetName(Profile::Game::WindowName);
  activity.SetAssets(assets);
  activity.SetTimestamps(timestamps);
  return activity;
}

bool IsSupported() { return true; }

void Init() {
  if (!Profile::Discord::ApplicationId) return;

  std::string const& idString = *Profile::Discord::ApplicationId;
  uint64_t applicationId = 0;
  const auto [end, error] = std::from_chars(
      idString.data(), idString.data() + idString.size(), applicationId);
  if (error != std::errc{}) {
    ImpLog(LogLevel::Error, LogChannel::General,
           "Invalid Discord application ID {:s}\n", idString);
    return;
  }

  CurrentState.emplace();
  CurrentState->ApplicationId = applicationId;
  CurrentState->Activity = CreateActivity(std::chrono::system_clock::now());
}

void OnScriptLoad(std::string_view fileName) {
  if (!CurrentState) return;

  const std::string name = std::filesystem::path(fileName).stem().string();
  if (name == CurrentState->Scene ||
      !Profile::Discord::SceneNames.contains(name)) {
    return;
  }

  CurrentState->Scene = name;
  ImpLog(LogLevel::Info, LogChannel::General, "Entered scene {:s}\n", name);
}

void Update() {
  if (!CurrentState) return;
  auto& [applicationId, client, activity, scene, nextRefresh] = *CurrentState;

  if (!UserConfig::CommonSettings.DiscordRichPresence) {
    client.reset();
    return;
  }

  if (!client) {
    client.emplace();
    client->SetApplicationId(applicationId);
    nextRefresh = {};
  }
  discordpp::RunCallbacks();

  std::string const& details = GetDetails(scene);
  const Clock::time_point now = Clock::now();
  if (activity.Details() == details && now < nextRefresh) return;

  activity.SetDetails(details);
  nextRefresh = now + RefreshInterval;
  client->UpdateRichPresence(
      activity, [](discordpp::ClientResult const& result) {
        if (result.Successful()) return;
        ImpLog(LogLevel::Debug, LogChannel::General,
               "Discord activity update failed: {:s}\n", result.ToString());
      });
}

void Shutdown() { CurrentState.reset(); }

}  // namespace Impacto::Discord
