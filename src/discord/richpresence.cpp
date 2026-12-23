#include "richpresence.h"

#include <chrono>
#include <cstdlib>
#include <ctime>
#include <optional>
#include <string>

#define DISCORDPP_IMPLEMENTATION
#include <discordpp.h>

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

constexpr auto RefreshInterval = 15s;

static std::optional<discordpp::Client> Client;
static bool Active = false;
static bool Changed = true;
static bool InGame = false;
static uint64_t StartTime = 0;
static std::string Scene;
static Clock::time_point NextRefresh{};

static bool IsInGame() {
  return (+Profile::Game::GameFeatures & +GameFeature::Sc3VirtualMachine) &&
         (ScrWork[SW_GAMESTATE] & 1);
}

static std::string GetDetails() {
  if (!InGame) return Profile::Discord::MenuText;
  if (Scene.empty()) return Profile::Discord::GameText;
  return Profile::Discord::SceneNames.at(Scene);
}

static discordpp::Activity GetActivity() {
  std::string const& gameKey = UserConfig::GetActiveGame();
  auto const& gameDef = Profile::GameDefinitions.at(gameKey);

  discordpp::ActivityAssets assets;
  assets.SetLargeImage(gameDef.DiscordImage.empty()
                           ? gameDef.IconGameKey.value_or(gameKey)
                           : gameDef.DiscordImage);
  assets.SetLargeText(Profile::Game::WindowName);

  discordpp::ActivityTimestamps timestamps;
  timestamps.SetStart(StartTime);

  discordpp::Activity activity;
  activity.SetType(discordpp::ActivityTypes::Playing);
  activity.SetName(Profile::Game::WindowName);
  activity.SetDetails(GetDetails());
  activity.SetAssets(assets);
  activity.SetTimestamps(timestamps);
  return activity;
}

void Init() {
  Active = !Profile::DiscordApplicationId.empty();
  StartTime = static_cast<uint64_t>(std::time(nullptr)) * 1000;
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

  if (!UserConfig::CommonSettings.DiscordRichPresence) {
    Client.reset();
    return;
  }

  if (!Client) {
    Client.emplace();
    Client->SetApplicationId(
        std::strtoull(Profile::DiscordApplicationId.c_str(), nullptr, 10));
    Changed = true;
  }
  discordpp::RunCallbacks();

  const bool inGame = IsInGame();
  const Clock::time_point now = Clock::now();
  if (!Changed && inGame == InGame && now < NextRefresh) return;

  Changed = false;
  InGame = inGame;
  NextRefresh = now + RefreshInterval;
  Client->UpdateRichPresence(
      GetActivity(), [](discordpp::ClientResult const& result) {
        if (result.Successful()) return;
        ImpLog(LogLevel::Debug, LogChannel::General,
               "Discord activity update failed: {:s}\n", result.ToString());
      });
}

void Shutdown() {
  Active = false;
  Client.reset();
}

}  // namespace Impacto::Discord
