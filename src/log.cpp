#include <time.h>
#include <algorithm>
#include <cctype>
#include <cstdarg>
#include <chrono>

#include <fmt/chrono.h>
#include <SDL3/SDL_log.h>
#include "userconfig.h"
#include "log.h"
#include "util.h"
#include "io/physicalfilestream.h"
namespace Impacto {

// TODO Color output in console?

static SDL_LogOutputFunction DefaultLoggingFunction = nullptr;
static std::unique_ptr<Io::PhysicalFileStream> FileLogStream = nullptr;

bool CheckLogConfig(LogLevel level, LogChannel channel) {
  const auto& commonSettings = UserConfig::CommonSettings;
  bool any = false;
  if ((commonSettings.LoggingToConsole || commonSettings.LoggingToFile) &&
      (level <= commonSettings.LogLvl) &&
      (commonSettings.LogChannels & channel) != LogChannel::None) {
    any = true;
  }
  return any;
}

void ConsoleWrite(LogLevel level, std::string_view str) {
  assert(level > LogLevel::Off && level < LogLevel::Max);
  switch (level) {
    case LogLevel::Fatal:
      SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "%s", str.data());
      break;
    case LogLevel::Error:
      SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "%s", str.data());
      break;
    case LogLevel::Warning:
      SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "%s", str.data());
      break;
    case LogLevel::Info:
      SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "%s", str.data());
      break;
    case LogLevel::Debug:
      SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "%s", str.data());
      break;
    case LogLevel::Trace:
      SDL_LogVerbose(SDL_LOG_CATEGORY_APPLICATION, "%s", str.data());
      break;
    default:
      assert(false);
  }
}

void ImpLogImpl(LogLevel level, LogChannel channel, fmt::string_view format,
                fmt::format_args args, size_t tailSize) {
  constexpr size_t maxChannelSize = 16;
  constexpr size_t maxTimestampSize = 21;
  assert(level > LogLevel::Off && channel > LogChannel::None);
  const size_t lineBufferSize =
      maxChannelSize + maxTimestampSize + tailSize + 1;
  auto* line = static_cast<char*>(ImpStackAlloc(lineBufferSize));

  std::string channelStr = ChannelToString(channel);
  time_t timestamp = time(nullptr);
  auto tsFormat = fmt::format_to_n(
      line, maxTimestampSize, "[{:%Y-%m-%d %H:%M:%S}]", fmt::gmtime(timestamp));
  auto channelFormat =
      fmt::format_to_n(tsFormat.out, maxChannelSize, "[{}] ", channelStr);
  auto tailFormat =
      fmt::vformat_to_n(channelFormat.out, tailSize + 1, format, args);
  *tailFormat.out = '\0';

  ConsoleWrite(level, line);
}

void LogToFile(void* userdata, [[maybe_unused]] int category,
               SDL_LogPriority priority, const char* message) {
  if (!FileLogStream) return;
  static constexpr const char* SDL_priority_prefixes[] = {
      "INVALID", "TRACE", "VERBOSE", "DEBUG",
      "INFO",    "WARN",  "ERROR",   "CRITICAL"};

  std::string logBuf =
      fmt::format("{:s}: {:s}\n", SDL_priority_prefixes[priority], message);
  FileLogStream->Write(logBuf.data(), logBuf.size());
  if (priority >= SDL_LOG_PRIORITY_WARN) FileLogStream->Flush();
}

void SDLLogger(void* userdata, [[maybe_unused]] int category,
               SDL_LogPriority priority, const char* message) {
  if (UserConfig::CommonSettings.LoggingToFile) {
    LogToFile(userdata, category, priority, message);
  }
  if (UserConfig::CommonSettings.LoggingToConsole) {
    DefaultLoggingFunction(userdata, category, priority, message);
  }
}

void SetSDLLogger(SDL_LogOutputFunction loggingFunction) {
  [[maybe_unused]] static const bool fetchDefaultLogger = [] {
    if (!DefaultLoggingFunction) {
      SDL_GetLogOutputFunction(&DefaultLoggingFunction, nullptr);
    }
    return true;
  }();

  if (loggingFunction) {
    SDL_SetLogOutputFunction(loggingFunction, nullptr);
  } else {
    SDL_SetLogOutputFunction(DefaultLoggingFunction, nullptr);
  }
}

static bool IsTimestampedLogFile(std::string_view filename,
                                 std::string_view stem, std::string_view ext) {
  // Matches: <stem>_YYYY-MM-DD_HH-MM-SSZ<ext>
  constexpr std::string_view pattern = "dddd-dd-dd_dd-dd-ddZ";
  if (filename.size() != stem.size() + 1 + pattern.size() + ext.size()) {
    return false;
  }
  if (!filename.starts_with(stem) || filename[stem.size()] != '_' ||
      !filename.ends_with(ext)) {
    return false;
  }
  const std::string_view ts = filename.substr(stem.size() + 1, pattern.size());
  for (size_t i = 0; i < pattern.size(); ++i) {
    if (pattern[i] == 'd') {
      if (!std::isdigit(static_cast<unsigned char>(ts[i]))) return false;
    } else if (ts[i] != pattern[i]) {
      return false;
    }
  }
  return true;
}

template <typename FileTime>
static auto SysTime(FileTime ft) {
  using namespace std::chrono;
  if constexpr (requires { clock_cast<system_clock>(ft); }) {
    return clock_cast<system_clock>(ft);
  } else {
    return FileTime::clock::to_sys(ft);
  }
}
void HandleExistingLogFile() {
  namespace fs = std::filesystem;

  std::error_code ec;
  const fs::path logFilePath(UserConfig::CommonSettings.LogFile);
  const auto status = fs::status(logFilePath, ec);
  if (ec) return;
  if (status.type() != fs::file_type::regular) {
    ImpLog(LogLevel::Error, LogChannel::IO,
           "Log file path \"{:s}\" exists but is not a regular file\n",
           logFilePath.string());
    return;
  }

  const fs::path dir =
      logFilePath.has_parent_path() ? logFilePath.parent_path() : fs::path(".");
  const std::string stem = logFilePath.stem().string();
  const std::string ext = logFilePath.extension().string();

  // Rename the existing log file with a UTC timestamp
  const auto oldLogFileTimestamp = fs::last_write_time(logFilePath, ec);
  if (ec) return;
  const auto utcTs =
      std::chrono::floor<std::chrono::seconds>(SysTime(oldLogFileTimestamp));
  const fs::path archivedPath =
      dir / fmt::format("{}_{:%Y-%m-%d_%H-%M-%S}Z{}", stem, utcTs, ext);
  fs::rename(logFilePath, archivedPath, ec);
  if (ec) return;

  // Collect existing timestamped log files in the same directory
  std::vector<std::pair<fs::path, fs::file_time_type>> logFiles;
  for (const auto& entry : fs::directory_iterator(dir, ec)) {
    if (ec) break;
    std::error_code entryEc;
    if (!entry.is_regular_file(entryEc) || entryEc) continue;
    if (IsTimestampedLogFile(entry.path().filename().string(), stem, ext)) {
      const auto mtime = entry.last_write_time(entryEc);
      if (!entryEc) {
        logFiles.emplace_back(entry.path(), mtime);
      }
    }
  }
  std::sort(logFiles.begin(), logFiles.end(),
            [](const auto& a, const auto& b) { return a.second < b.second; });

  // Delete old log files if there are more than 5
  constexpr size_t maxLogFiles = 5;
  if (logFiles.size() > maxLogFiles) {
    for (size_t i = 0; i < logFiles.size() - maxLogFiles; ++i) {
      std::error_code removeEc;
      fs::remove(logFiles[i].first, removeEc);
    }
  }
}

void LogInitFile() {
  if (UserConfig::CommonSettings.LogFile.empty() ||
      !UserConfig::CommonSettings.LoggingToFile) {
    FileLogStream.reset();
    return;
  }

  using CF = Io::PhysicalFileStream::CreateFlagsMode;
  Io::Stream* stream;
  if (!FileLogStream ||
      FileLogStream->Meta.FileName != UserConfig::CommonSettings.LogFile) {
    if (Io::PathExists(UserConfig::CommonSettings.LogFile) == IoError_OK &&
        Io::GetFileSize(UserConfig::CommonSettings.LogFile) > 0) {
      HandleExistingLogFile();
    }

    IoError err = Io::PhysicalFileStream::Create(
        UserConfig::CommonSettings.LogFile, &stream,
        CF::CREATE | CF::CREATE_DIRS | CF::WRITE | CF::UNBUFFERED |
            CF::TRUNCATE);
    if (err != IoError_OK) {
      ImpLog(LogLevel::Error, LogChannel::IO,
             "Failed to open save file for writing\n");
      return;
    }
    FileLogStream.reset(static_cast<Io::PhysicalFileStream*>(stream));
  }
}

void LogInit() {
  SetSDLLogger(SDLLogger);
  SDL_SetLogPriority(SDL_LOG_CATEGORY_APPLICATION, SDL_LOG_PRIORITY_VERBOSE);
  LogInitFile();
}

std::string GetDefaultLogFile() {
  constexpr std::string_view logFileName = "Impacto_Log.txt";
  std::filesystem::path result;
#if defined(__SWITCH__)
  return std::string(logFileName);
#elif defined(__ANDROID__)
  result = Io::GetAndroidChosenDir();
  return (result / logFileName).string();
#else
  char* prefPath = SDL_GetPrefPath("Committee of Zero", "Impacto");
  if (!prefPath || *prefPath == '\0') {
    ImpLog(LogLevel::Error, LogChannel::IO,
           "Failed to get writable preferences path, error: {}\n",
           SDL_GetError());
    if (prefPath) SDL_free(prefPath);
    return {};
  } else {
    result = std::filesystem::path(prefPath);
    SDL_free(prefPath);
  }
  return (result / logFileName).string();
#endif
}

#ifndef IMPACTO_DISABLE_OPENGL
void GLAPIENTRY LogGLMessageCallback(GLenum source, GLenum type, GLuint id,
                                     GLenum severity, GLsizei length,
                                     const GLchar* message,
                                     const void* userParam) {
  LogLevel level;
  switch (severity) {
    case GL_DEBUG_SEVERITY_HIGH_ARB:
      level = LogLevel::Error;
      break;
    case GL_DEBUG_SEVERITY_MEDIUM_ARB:
      level = LogLevel::Warning;
      break;
    case GL_DEBUG_SEVERITY_LOW_ARB:
    default:
      level = LogLevel::Info;
      break;
  }

  const char typeError[] = "Error";
  const char typeDeprecated[] = "DeprecatedBehaviour";
  const char typeUB[] = "UndefinedBehaviour";
  const char typePerf[] = "Performance";
  const char typePortability[] = "Portability";
  const char typeOther[] = "Other";

  const char* typeStr;
  switch (type) {
    case GL_DEBUG_TYPE_ERROR_ARB:
      typeStr = typeError;
      break;
    case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR_ARB:
      typeStr = typeDeprecated;
      break;
    case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR_ARB:
      typeStr = typeUB;
      break;
    case GL_DEBUG_TYPE_PERFORMANCE_ARB:
      typeStr = typePerf;
      break;
    case GL_DEBUG_TYPE_PORTABILITY_ARB:
      typeStr = typePortability;
      break;
    case GL_DEBUG_TYPE_OTHER_ARB:
    default:
      typeStr = typeOther;
      break;
  }

  const char sourceApi[] = "API";
  const char sourceSc[] = "ShaderCompiler";
  const char sourceWin[] = "WindowSystem";
  const char source3rdParty[] = "ThirdParty";
  const char sourceApplication[] = "Application";
  const char sourceOther[] = "Other";

  const char* sourceStr;
  switch (source) {
    case GL_DEBUG_SOURCE_API_ARB:
      sourceStr = sourceApi;
      break;
    case GL_DEBUG_SOURCE_SHADER_COMPILER_ARB:
      sourceStr = sourceSc;
      break;
    case GL_DEBUG_SOURCE_WINDOW_SYSTEM_ARB:
      sourceStr = sourceWin;
      break;
    case GL_DEBUG_SOURCE_THIRD_PARTY_ARB:
      sourceStr = source3rdParty;
      break;
    case GL_DEBUG_SOURCE_APPLICATION_ARB:
      sourceStr = sourceApplication;
      break;
    case GL_DEBUG_SOURCE_OTHER_ARB:
    default:
      sourceStr = sourceOther;
      break;
  }

  ImpLog(level, LogChannel::GL,
         "type={:s}, source={:s}, id={:d}, message: {:s}\n", typeStr, sourceStr,
         id, message);
}
#endif

}  // namespace Impacto