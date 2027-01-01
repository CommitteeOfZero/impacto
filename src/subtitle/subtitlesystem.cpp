#include <fmt/format.h>
#include "subtitlesystem.h"

#ifndef IMPACTO_DISABLE_ASS
#include "ass/subtitlerenderer.h"
#endif

#include "../util.h"
#include "../profile/game.h"
#include "../profile/profile.h"
#include "../userconfig.h"
#include "../profile/subtitle.h"
#include "../log.h"
#include "../io/physicalfilestream.h"

namespace Impacto::Subtitle {

void SubtitleInit() {
  switch (UserConfig::AdvancedSettings.SubtitleAssBackend) {
#ifndef IMPACTO_DISABLE_LIBASS
    case SubtitleAssBackendType::LibAss:
      Ass::SubtitleRenderer::InitSystem();
      break;
#endif
    case SubtitleAssBackendType::None:
      break;
    default:
      ImpLog(LogLevel::Warning, LogChannel::Subtitle,
             "Unknown or unsupported ass subtitle backend selected!.\n");
  }
  switch (UserConfig::AdvancedSettings.SubtitleTextBackend) {
    case SubtitleTextBackendType::None:
      break;
    default:
      ImpLog(LogLevel::Warning, LogChannel::Subtitle,
             "Unknown or unsupported text subtitle backend selected!.\n");
  }
  switch (UserConfig::AdvancedSettings.SubtitleBmpBackend) {
    case SubtitleBmpBackendType::None:
      break;
    default:
      ImpLog(LogLevel::Warning, LogChannel::Subtitle,
             "Unknown or unsupported bitmap subtitle backend selected!.\n");
  }
}

SubtitlePlayer::SubtitlePlayer(float width, float height) {
  switch (UserConfig::AdvancedSettings.SubtitleAssBackend) {
#ifndef IMPACTO_DISABLE_LIBASS
    case SubtitleAssBackendType::LibAss:
      Backends[GetBackendIndex(Profile::Subtitle::SubtitleType::Ass)] =
          std::make_unique<Ass::SubtitleRenderer>(*this, width, height);
      break;
#endif
    case SubtitleAssBackendType::None:
      break;
  }
  switch (UserConfig::AdvancedSettings.SubtitleTextBackend) {
    case SubtitleTextBackendType::None:
      break;
  }
  switch (UserConfig::AdvancedSettings.SubtitleBmpBackend) {
    case SubtitleBmpBackendType::None:
      break;
  }
}

bool SubtitlePlayer::CanAddTrack(
    int trackId, Profile::Subtitle::SubtitleType type,
    Profile::Subtitle::SubtitleConfigType config) const {
  using UserConfig::EnhancementsSettings;
  const auto& backend = Backends[GetBackendIndex(type)];
  if (!backend) {
    ImpLog(LogLevel::Warning, LogChannel::Subtitle,
           "Subtitle backend not initialized for {}", type);
    return false;
  }
  if ((+config & +EnhancementsSettings.SubtitleConfig) == 0) {
    ImpLog(LogLevel::Info, LogChannel::Subtitle,
           "Current subtitle mode is {}, skipping track {}, which is mode {}",
           EnhancementsSettings.SubtitleConfig, trackId, config);
    return false;
  }
  return true;
}

void SubtitlePlayer::AddTrackFile(
    int trackId, Profile::Subtitle::SubtitleType type, std::string const& path,
    Profile::Subtitle::SubtitleConfigType config) {
  if (!CanAddTrack(trackId, type, config)) return;
  auto& backend = Backends[GetBackendIndex(type)];
  Io::Stream* subtitleFileStream{};
  if (Io::PhysicalFileStream::Create(path, &subtitleFileStream) !=
      IoError::IoError_OK) {
    ImpLog(LogLevel::Warning, LogChannel::Subtitle,
           "Failed to read subtitle file {}", path);
    return;
  }
  std::vector<char> dataBuffer;

  dataBuffer.resize(subtitleFileStream->Meta.Size);
  subtitleFileStream->Read(dataBuffer.data(), dataBuffer.size());
  backend->AddTrackFile(trackId, dataBuffer);
  delete subtitleFileStream;
}

void SubtitlePlayer::PushEntry(int trackId, SubtitleEntry entry) {
  auto trackTypeItr = TrackTypeMap.find(trackId);
  if (trackTypeItr == TrackTypeMap.end()) {
    ImpLog(LogLevel::Warning, LogChannel::Subtitle,
           "Track {} not found in Subtitle Track Map", trackId);
    return;
  }
  auto type = trackTypeItr->second;
  const auto backendIndex = GetBackendIndex(type);
  auto& backend = Backends[backendIndex];
  if (!backend) {
    ImpLog(LogLevel::Warning, LogChannel::Subtitle,
           "Subtitle backend not initialized for {}", type);
    return;
  }
  backend->AddSubtitleEntry(trackId, std::move(entry));
}

void SubtitlePlayer::UpdateElapsedTime(Video::Clock::Microseconds elapsedTime) {
  for (auto& backend : Backends) {
    if (backend) {
      backend->Update(elapsedTime);
    };
  }
}

void SubtitlePlayer::Render() {
  for (auto& backend : Backends) {
    if (backend) {
      backend->Render();
    };
  }
}

int8_t SubtitlePlayer::GetBackendIndex(
    Profile::Subtitle::SubtitleType type) const {
  switch (type) {
    case Profile::Subtitle::SubtitleType::Ass:
      return 0;
    case Profile::Subtitle::SubtitleType::Bitmap:
      return 1;
    case Profile::Subtitle::SubtitleType::Text:
      return 2;
    case Profile::Subtitle::SubtitleType::None:
      break;
  }
  throw std::runtime_error(fmt::format("Invalid SubtitleType {}", type));
}

}  // namespace Impacto::Subtitle