#include "userconfig.h"

#include <optional>

#include <fmt/ranges.h>
#include <toml.hpp>
#include "io/physicalfilestream.h"
#include "profile/gamedefinitions.h"
#include "log.h"
#include "util.h"

namespace toml {
using namespace Impacto::UserConfig;

template <typename T>
  requires std::is_enum_v<T>
struct from<T> {
  static T from_toml(const toml::value& v) {
    std::optional<T> enumOpt;
    auto enumStr = toml::get<std::string_view>(v);

    std::string errStr;
    if constexpr (magic_enum::is_flags_v<T>) {
      if (enumStr.empty()) {
        // Empty flag list would otherwise be flagged as an error by magic_enum
        enumOpt = T{0};
      } else {
        enumOpt = magic_enum::enum_flags_cast<T>(enumStr);
        if (!enumOpt)
          errStr = fmt::format(
              "Expected a combination of following flags (join with '|'): {}",
              magic_enum::enum_values<T>());
      }
    } else {
      enumOpt = magic_enum::enum_cast<T>(enumStr);
      if (!enumOpt)
        errStr =
            fmt::format("Expected one of {}", magic_enum::enum_values<T>());
    }

    if (!errStr.empty()) {
      auto err = toml::make_error_info(errStr, v, "but got invalid value");
      throw toml::type_error(toml::format_error("", err), v.location());
    }

    return *enumOpt;
  }
};

template <typename T>
  requires std::is_enum_v<T>
struct into<T> {
  template <typename TC>
  static toml::basic_value<TC> into_toml(const T& v) {
    using value_type = toml::basic_value<TC>;
    using string_type = typename value_type::string_type;

    std::string enumStr;
    if constexpr (magic_enum::is_flags_v<T>)
      enumStr = magic_enum::enum_flags_name<T>(v);
    else
      enumStr = magic_enum::enum_name<T>(v);

    return value_type(string_type{enumStr});
  }
};

template <>
struct from<Impacto::LogChannel> {
  static Impacto::LogChannel from_toml(const toml::value& v) {
    auto enumStr = toml::get<std::string_view>(v);

    std::optional<Impacto::LogChannel> channelOpt =
        Impacto::StringToChannel(enumStr);

    if (!channelOpt) {
      std::string errStr = fmt::format(
          "Expected one of {}, All!\n", enumStr,
          fmt::join(magic_enum::enum_names<Impacto::LogChannel>(), ", "));
      auto err = toml::make_error_info(errStr, v, "but got invalid value");
      throw toml::type_error(toml::format_error("", err), v.location());
    }

    return *channelOpt;
  }
};

template <>
struct into<Impacto::LogChannel> {
  template <typename TC>
  static toml::basic_value<TC> into_toml(const Impacto::LogChannel& v) {
    using value_type = toml::basic_value<TC>;
    using string_type = typename value_type::string_type;

    return value_type(string_type{Impacto::ChannelToString(v)});
  }
};

}  // namespace toml

// clang-format off
TOML11_DEFINE_CONVERSION_NON_INTRUSIVE(
  Impacto::UserConfig::GameConfig,
  ResolutionWidth,
  ResolutionHeight,
  MaxFPS,
  UseVSync,
  PatchProfile,
  UsePatch,
  Display
)

TOML11_DEFINE_CONVERSION_NON_INTRUSIVE(
  Impacto::UserConfig::Config,
  ResolutionWidth,
  ResolutionHeight,
  EnabledNotifications,
  LogFile,
  LogLvl,
  LogChannels,
  LoggingToConsole,
  LoggingToFile,
  SwapConfirmCancelButtons,
  DiscordRichPresence
)

TOML11_DEFINE_CONVERSION_NON_INTRUSIVE(
  Impacto::UserConfig::AdvancedConfig,
  ActiveRenderer,
  VideoPlayer,
  ActiveAudioBackend,
  SubtitleAssBackend,
  SubtitleTextBackend,
  SubtitleBmpBackend,
  ForceBorderless
)

TOML11_DEFINE_CONVERSION_NON_INTRUSIVE(
  Impacto::UserConfig::CHLCCEnhancements,
  DelusionMousePatch
)
TOML11_DEFINE_CONVERSION_NON_INTRUSIVE(
  Impacto::UserConfig::CCLCCEnhancements,
  DelusionMousePatch
)
TOML11_DEFINE_CONVERSION_NON_INTRUSIVE(
  Impacto::UserConfig::EnhancementsConfig,
  SubtitleConfig,
  CloseBacklogWhenReachedEnd,
  CHLCC,
  CCLCC
)

// clang-format on

namespace Impacto::UserConfig {

static std::string ActiveGame;

static void LoadUserConfig(toml::value& tomlConfig);

static void MergeToml(toml::value& base, const toml::value& other) {
  if (base.is_table() && other.is_table()) {
    for (const auto& [k, v] : other.as_table()) {
      if (base.contains(k))
        MergeToml(base.at(k), v);
      else
        base[k] = v;
    }
  } else {
    base = other;
  }
}

template <typename T>
static T LoadMerged(const toml::value& loadedCfgEntry, const T& defaultValue) {
  if constexpr (is_map_type<T>) {
    if (!loadedCfgEntry.is_table())
      throw std::runtime_error("Expected a table for map type in user config");

    using mapped_type = typename T::mapped_type;
    T result;
    for (const auto& [k, v] : loadedCfgEntry.as_table()) {
      auto value = LoadMerged<mapped_type>(v, mapped_type{});
      result.emplace(k, value);
    }
    return result;

  } else if constexpr (is_vector_type<T>) {
    if (!loadedCfgEntry.is_array())
      throw std::runtime_error(
          "Expected an array for vector type in user config");

    using value_type = typename T::value_type;
    T result;
    for (const auto& v : loadedCfgEntry.as_array()) {
      auto value = LoadMerged<typename T::value_type>(v, value_type{});
      result.push_back(value);
    }
    return result;

  } else {
    toml::value result{defaultValue};
    MergeToml(result, loadedCfgEntry);
    return toml::get<T>(result);
  }
}

template <typename T>
static T LoadConfigValueOr(const toml::value& config, const std::string& key,
                           T defaultValue = T{}) {
  if (!config.contains(key))
    return defaultValue;
  else
    return LoadMerged<T>(config.at(key), defaultValue);
}

static std::unique_ptr<Io::PhysicalFileStream> openTomlFile(
    Io::PhysicalFileStream::CreateFlags flags) {
  std::unique_ptr<Io::PhysicalFileStream> userConfigFile;
  Io::Stream* stream;
  const IoError fileOpenRes =
      Io::PhysicalFileStream::Create(UserConfigPath, &stream, flags);
  if (fileOpenRes != IoError_OK) {
    throw std::runtime_error("Failed to open user configuration file.");
  }
  ImpLog(LogLevel::Debug, LogChannel::Config, "Opening config file \"{}\"\n",
         UserConfigPath);

  userConfigFile.reset(static_cast<Io::PhysicalFileStream*>(stream));
  return userConfigFile;
}

void Configure() {
  constexpr auto fileName = "userconfig.toml";
  std::string fileContents;
  {
    if (UserConfigPath.empty()) {
      std::filesystem::path configDir = Io::GetPlatformConfigDir();
      UserConfigPath = (configDir / fileName).string();
    }
    const IoError existsResult = Io::PathExists(UserConfigPath);
    if (existsResult == IoError_Fail) {
      throw std::runtime_error("Failed to check user configuration file.");
    }

    const bool fileMissing = existsResult == IoError_NotFound;
    if (fileMissing) {
      ImpLog(LogLevel::Info, LogChannel::Profile,
             "Configuration file \"{}\" doesn't exist, creating now.\n",
             UserConfigPath);
    }

    using CF = Io::PhysicalFileStream::CreateFlagsMode;
    auto userConfigFile = openTomlFile(CF::READ | CF::CREATE | CF::CREATE_DIRS);
    fileContents.resize(userConfigFile->Meta.Size, '\0');
    userConfigFile->Read(fileContents.data(), userConfigFile->Meta.Size);
  }

  auto parseResult = toml::try_parse_str(fileContents, toml::spec::v(1, 1, 0));
  if (parseResult.is_err()) {
    ImpLog(LogLevel::Fatal, LogChannel::Config,
           "Error parsing user config: \n");
    for (const auto& err : parseResult.as_err()) {
      ImpLog(LogLevel::Fatal, LogChannel::Config, "\t{}\n",
             toml::format_error(err));
    }
    throw std::runtime_error("Failed to parse user configuration file.");
  }
  auto&& tomlConfig = parseResult.as_ok();

  LoadUserConfig(tomlConfig);
  WriteUserConfig();
}

void LoadUserConfig(toml::value& tomlConfig) {
  ImpLog(LogLevel::Info, LogChannel::Config, "Loading user config\n");

  CommonSettings =
      LoadConfigValueOr<decltype(CommonSettings)>(tomlConfig, "CommonSettings");
  LogInitFile();
  GameSettings =
      LoadConfigValueOr<decltype(GameSettings)>(tomlConfig, "GameSettings");
  AdvancedSettings = LoadConfigValueOr<decltype(AdvancedSettings)>(
      tomlConfig, "AdvancedSettings");
  EnhancementsSettings = LoadConfigValueOr<decltype(EnhancementsSettings)>(
      tomlConfig, "EnhancementsSettings");

  for (auto& [gameProfile, gameDef] : Profile::GameDefinitions) {
    if (gameDef.Hidden) continue;
    auto&& [itr, wasInserted] =
        GameSettings.try_emplace(gameProfile, UserConfig::GameConfig{});

    // If not existing, add top patch.
    if (wasInserted && !gameDef.Patch.Empty()) {
      itr->second.UsePatch = true;
      itr->second.PatchProfile = gameDef.Patch.begin()->Name;
    }
  }
  ImpLog(LogLevel::Info, LogChannel::Config, "Loaded user config\n");
};

void RestoreSettingsDefaults() {
  // Enhancements is excluded since that's in a separate tab
  CommonSettings = decltype(CommonSettings){};
  AdvancedSettings = decltype(AdvancedSettings){};
  GameSettings = decltype(GameSettings){};

  for (auto& [gameProfile, gameDef] : Profile::GameDefinitions) {
    if (gameDef.Hidden) continue;
    GameSettings.try_emplace(gameProfile, UserConfig::GameConfig{});
  }

  LogInitFile();
}

GameConfig& ActiveGameSettings() { return GameSettings[GetActiveGame()]; }

bool GetEffectiveVSync() {
  if (!ActiveGame.empty()) {
    return ActiveGameSettings().UseVSync;
  }
  return true;
}

std::optional<uint16_t> GetEffectiveMaxFPS() {
  if (!ActiveGame.empty()) {
    return ActiveGameSettings().MaxFPS;
  }
  return std::nullopt;
}

std::string const& GetEffectiveLogFile() {
  if (LogConfigOverrides.LogFile.has_value()) {
    return *LogConfigOverrides.LogFile;
  }
  return CommonSettings.LogFile;
}

LogLevel GetEffectiveLogLevel() {
  return LogConfigOverrides.LogLvl.value_or(CommonSettings.LogLvl);
}

LogChannel GetEffectiveLogChannels() {
  return LogConfigOverrides.LogChannels.value_or(CommonSettings.LogChannels);
}

bool GetEffectiveLoggingToFile() {
  return LogConfigOverrides.LogFile.has_value() || CommonSettings.LoggingToFile;
}

std::string const& GetActiveGame() { return ActiveGame; }

void SetActiveGame(std::string activeGame) {
  ActiveGame = std::move(activeGame);
}

std::optional<std::string_view> GetPatchProfile() {
  if (!PatchProfileOverride.empty()) {
    return PatchProfileOverride;
  }

  auto const& gameSettings = ActiveGameSettings();
  if (gameSettings.UsePatch) {
    return gameSettings.PatchProfile;
  }

  return std::nullopt;
}

void WriteUserConfig() {
  ImpLog(LogLevel::Info, LogChannel::Config, "Saving user config\n");

  // Reparse to preserve comments and formatting
  using CF = Io::PhysicalFileStream::CreateFlagsMode;

  ImpLog(LogLevel::Debug, LogChannel::Config, "Reparsing config file\n");
  auto userConfigFile = openTomlFile(CF::READ | CF::WRITE);
  std::string fileContents(userConfigFile->Meta.Size, '\0');
  userConfigFile->Read(fileContents.data(), userConfigFile->Meta.Size);

  auto parseResult = toml::try_parse_str<toml::ordered_type_config>(
      fileContents, toml::spec::v(1, 1, 0));
  if (parseResult.is_err()) {
    ImpLog(LogLevel::Fatal, LogChannel::Config,
           "Error parsing user config: \n");
    for (const auto& err : parseResult.as_err()) {
      ImpLog(LogLevel::Fatal, LogChannel::Config, "\t{}\n",
             toml::format_error(err));
    }
    throw std::runtime_error("Failed to parse user configuration file.");
  }

  ImpLog(LogLevel::Debug, LogChannel::Config, "Parsed user config from file\n");
  auto&& tomlConfig = parseResult.as_ok();

  ImpLog(LogLevel::Debug, LogChannel::Config,
         "Serializing current configuration\n");
  tomlConfig["GameSettings"] = GameSettings;
  tomlConfig["CommonSettings"] = CommonSettings;
  tomlConfig["AdvancedSettings"] = AdvancedSettings;
  tomlConfig["EnhancementsSettings"] = EnhancementsSettings;

  ImpLog(LogLevel::Debug, LogChannel::Config, "Formatting TOML String\n");
  std::string tomlContents = toml::format(tomlConfig, toml::spec::v(1, 1, 0));

  ImpLog(LogLevel::Debug, LogChannel::Config, "Writing user config to file\n");

  userConfigFile = nullptr;
  userConfigFile = openTomlFile(CF::WRITE | CF::CREATE | CF::TRUNCATE);
  userConfigFile->Write(tomlContents.data(), tomlContents.size());
  ImpLog(LogLevel::Info, LogChannel::Config, "Saved user config\n");
}

}  // namespace Impacto::UserConfig
