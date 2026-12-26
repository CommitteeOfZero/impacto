#include "audiosystem.h"
#include "controlleraudio.h"
#include "../userconfig.h"
#include "../log.h"
#include "../profile/game.h"
#include "../profile/scriptvars.h"
#include "../profile/configsystem.h"
#include "../text/dialoguepage.h"

#ifndef IMPACTO_DISABLE_OPENAL
#include "openal/audiobackend.h"
#endif

#include <algorithm>
#include <utility>

namespace Impacto {
namespace Audio {

using namespace Impacto::Profile::ScriptVars;

static bool IsInit = false;

template <typename GroupDef>
static AudioChannel* GetNextChannelInGroupImpl(GroupDef& groupDef) {
  if constexpr (GroupDef::ChannelIds.size() == 0) {
    return nullptr;
  } else {
    for (AudioChannelId id : GroupDef::ChannelIds) {
      if (Channels[id] && Channels[id]->GetState() == ACS_Stopped) {
        return Channels[id].get();
      }
    }

    AudioChannelId selectedId = GroupDef::ChannelIds[groupDef.NextIndex];
    groupDef.NextIndex = (groupDef.NextIndex + 1) % GroupDef::ChannelIds.size();
    return Channels[selectedId].get();
  }
}

AudioChannel* GetNextChannelInGroup(AudioChannelGroup group) {
  switch (group) {
    case ACG_BGM:
      return GetNextChannelInGroupImpl(std::get<ACG_BGM>(ChannelGroups));
    case ACG_SE:
      return GetNextChannelInGroupImpl(std::get<ACG_SE>(ChannelGroups));
    case ACG_Voice:
      return GetNextChannelInGroupImpl(std::get<ACG_Voice>(ChannelGroups));
    case ACG_Movie:
      return GetNextChannelInGroupImpl(std::get<ACG_Movie>(ChannelGroups));
    case ACG_Count:
      return nullptr;
  }
  return nullptr;
}

template <typename GroupDef>
static void StopChannelGroupImpl(float fadeOut) {
  for (AudioChannelId id : GroupDef::ChannelIds) {
    if (Channels[id]) {
      Channels[id]->Stop(fadeOut);
    }
  }
}

void StopChannelGroup(AudioChannelGroup group, float fadeOut) {
  switch (group) {
    case ACG_BGM:
      StopChannelGroupImpl<
          std::tuple_element_t<ACG_BGM, decltype(ChannelGroups)>>(fadeOut);
      break;
    case ACG_SE:
      StopChannelGroupImpl<
          std::tuple_element_t<ACG_SE, decltype(ChannelGroups)>>(fadeOut);
      break;
    case ACG_Voice:
      StopChannelGroupImpl<
          std::tuple_element_t<ACG_Voice, decltype(ChannelGroups)>>(fadeOut);
      break;
    case ACG_Movie:
      StopChannelGroupImpl<
          std::tuple_element_t<ACG_Movie, decltype(ChannelGroups)>>(fadeOut);
      break;
    case ACG_Count:
      break;
  }
}

template <typename GroupDef>
static void PauseChannelGroupImpl() {
  for (AudioChannelId id : GroupDef::ChannelIds) {
    if (Channels[id]) {
      Channels[id]->Pause();
    }
  }
}

void PauseChannelGroup(AudioChannelGroup group) {
  switch (group) {
    case ACG_BGM:
      PauseChannelGroupImpl<
          std::tuple_element_t<ACG_BGM, decltype(ChannelGroups)>>();
      break;
    case ACG_SE:
      PauseChannelGroupImpl<
          std::tuple_element_t<ACG_SE, decltype(ChannelGroups)>>();
      break;
    case ACG_Voice:
      PauseChannelGroupImpl<
          std::tuple_element_t<ACG_Voice, decltype(ChannelGroups)>>();
      break;
    case ACG_Movie:
      PauseChannelGroupImpl<
          std::tuple_element_t<ACG_Movie, decltype(ChannelGroups)>>();
      break;
    case ACG_Count:
      break;
  }
}

template <typename GroupDef>
static void ResumeChannelGroupImpl() {
  for (AudioChannelId id : GroupDef::ChannelIds) {
    if (Channels[id]) {
      Channels[id]->Resume();
    }
  }
}

void ResumeChannelGroup(AudioChannelGroup group) {
  switch (group) {
    case ACG_BGM:
      ResumeChannelGroupImpl<
          std::tuple_element_t<ACG_BGM, decltype(ChannelGroups)>>();
      break;
    case ACG_SE:
      ResumeChannelGroupImpl<
          std::tuple_element_t<ACG_SE, decltype(ChannelGroups)>>();
      break;
    case ACG_Voice:
      ResumeChannelGroupImpl<
          std::tuple_element_t<ACG_Voice, decltype(ChannelGroups)>>();
      break;
    case ACG_Movie:
      ResumeChannelGroupImpl<
          std::tuple_element_t<ACG_Movie, decltype(ChannelGroups)>>();
      break;
    case ACG_Count:
      break;
  }
}

static bool ShouldPlayOnController(AudioChannel const* channel) {
  if (!Profile::ConfigSystem::UseSpeaker || !channel ||
      channel->GetState() == ACS_Stopped) {
    return false;
  }

  AudioStream const* stream = channel->GetStream();
  if (!stream) return false;

  Io::Stream const* baseStream = stream->GetBaseStream();
  if (!baseStream || baseStream->Meta.ArchiveMountPoint != "voice") {
    return false;
  }

  return std::ranges::find(Profile::Game::SpeakerVoiceLines,
                           baseStream->Meta.Id) !=
         Profile::Game::SpeakerVoiceLines.end();
}

static void UpdateControllerChannelOutput() {
  AudioChannel* channel = Channels[AC_VOICE0].get();
  if (!channel) return;

  const AudioOutputId output =
      (ControllerAudio::IsAvailable() && ShouldPlayOnController(channel))
          ? AO_Controller
          : AO_Main;
  if (channel->GetOutput() != output) channel->SetOutput(output);
}

void AudioShutdown() {
  for (int i = 0; i < AC_Count; i++) {
    Channels[i] = nullptr;
  }
  IsInit = false;
  ControllerAudio::Shutdown();
  Backend->Shutdown();
}

void AudioInit() {
  assert(IsInit == false);
  ImpLog(LogLevel::Info, LogChannel::Audio, "Initialising audio system\n");

  switch (UserConfig::AdvancedSettings.ActiveAudioBackend) {
#ifndef IMPACTO_DISABLE_OPENAL
    case AudioBackendType::OpenAL: {
      Backend = new OpenAL::AudioBackend();
    } break;
#endif
    case AudioBackendType::None:
    default: {
      ImpLog(LogLevel::Warning, LogChannel::Audio,
             "Unknown or unsupported audio backend selected! You will not hear "
             "audio.\n");
      Backend = new AudioBackend();
    }
  }

  if (!Backend->Init()) return;
  if (+Profile::Game::GameFeatures & +GameFeature::ControllerSpeaker) {
    ControllerAudio::Init();
  }
  for (int i = AC_SE0; i <= AC_SE2; i++)
    Channels[i] = AudioChannel::Create((AudioChannelId)i, ACG_SE);
  for (int i = AC_VOICE0; i <= AC_REV; i++)
    Channels[i] = AudioChannel::Create((AudioChannelId)i, ACG_Voice);
  for (int i = AC_BGM0; i <= AC_BGM2; i++)
    Channels[i] = AudioChannel::Create((AudioChannelId)i, ACG_BGM);

  Channels[AC_SSE0] = AudioChannel::Create(AC_SSE0, ACG_SE);
  Channels[AC_SSE1] = AudioChannel::Create(AC_SSE1, ACG_SE);
  Channels[AC_SSE2] = AudioChannel::Create(AC_SSE2, ACG_SE);
  Channels[AC_SSE3] = AudioChannel::Create(AC_SSE3, ACG_SE);

  IsInit = true;
}

void AudioReinit() {
  if (Backend->Reinit()) {
    ImpLog(LogLevel::Info, LogChannel::Audio, "Reinitializing audio system\n");
    if (Backend->ReopenSupported()) return;
  }

  for (int i = AC_SE0; i <= AC_SE2; i++) Channels[i]->Reinit();
  for (int i = AC_VOICE0; i <= AC_REV; i++) Channels[i]->Reinit();
  for (int i = AC_BGM0; i <= AC_BGM2; i++) Channels[i]->Reinit();

  Channels[AC_SSE0]->Reinit();
  Channels[AC_SSE1]->Reinit();
  Channels[AC_SSE2]->Reinit();
  Channels[AC_SSE3]->Reinit();
}

void AudioSubtitlesStart(AudioChannel* channel) {
  using Profile::Subtitle::SubtitleMappings;
  std::optional<Subtitle::SubtitlePlayer> player;

  if (channel->GetGroup() != AudioChannelGroup::ACG_BGM) return;
  AudioStream const* bgmStream = channel->GetStream();

  auto bgmSubtitleMapItr = SubtitleMappings.find("bgm");
  if (bgmSubtitleMapItr == SubtitleMappings.end()) return;
  auto mappingsItr =
      bgmSubtitleMapItr->second.find(bgmStream->GetBaseStream()->Meta.FileName);
  if (mappingsItr == bgmSubtitleMapItr->second.end()) {
    mappingsItr =
        bgmSubtitleMapItr->second.find(bgmStream->GetBaseStream()->Meta.Id);
  }
  if (mappingsItr == bgmSubtitleMapItr->second.end()) return;

  SubtitlePlayers[channel->GetId() - AC_BGM0].emplace(
      Profile::Game::DesignWidth, Profile::Game::DesignHeight);
  int trackId = 0;
  for (auto const& subFile : mappingsItr->second) {
    if (!subFile.Path) continue;
    SubtitlePlayers[channel->GetId() - AC_BGM0]->AddTrackFile(
        trackId++, subFile.Type, *subFile.Path, subFile.Config);
  }
}

void PlayInGroup(AudioChannelGroup group, std::string const& mountpoint,
                 uint32_t fileId, bool loop, float fadeIn) {
  AudioChannel* channel = GetNextChannelInGroup(group);
  if (channel) {
    channel->Play(mountpoint, fileId, loop, fadeIn);
  }
}

void PlayInGroup(AudioChannelGroup group, std::string const& mountpoint,
                 std::string const& fileName, bool loop, float fadeIn) {
  AudioChannel* channel = GetNextChannelInGroup(group);
  if (channel) {
    channel->Play(mountpoint, fileName, loop, fadeIn);
  }
}

void AudioUpdate(float dt) {
  if (+Profile::Game::GameFeatures & +GameFeature::ControllerSpeaker) {
    ControllerAudio::Update(Profile::ConfigSystem::UseSpeaker);
    UpdateControllerChannelOutput();
  }

  // Set voice modifier for each voice channel
  for (int i = AC_VOICE0; i <= AC_VOICE2; i++) {
    const int charId = DialoguePages[i - AC_VOICE0].CurrentVoiceCharacterId;
    const int mappedCharId = SW_CHARACTERIDMAPPING == 0
                                 ? charId
                                 : ScrWork[SW_CHARACTERIDMAPPING + charId];
    const float voiceVolumeModifier =
        Profile::ConfigSystem::VoiceMuted[mappedCharId]
            ? 0.0f
            : Profile::ConfigSystem::VoiceVolume[mappedCharId];
    Channels[i]->SetVolume(voiceVolumeModifier);
  }

  for (int i = 0; i < AC_Count; i++) {
    Channels[i]->Update(dt);
  }
}

void AudioSubtitlesUpdate() {
  for (int i = 0; i < ssize(SubtitlePlayers); i++) {
    if (!SubtitlePlayers[i]) continue;
    auto const* currentChannel = Channels[i + AC_BGM0].get();
    switch (currentChannel->GetState()) {
      case ACS_Stopped:
        SubtitlePlayers[i].reset();
        break;
      case ACS_Paused:
        break;
      case ACS_Playing:
      case ACS_FadingIn:
      case ACS_FadingOut: {
        auto durationSec =
            std::chrono::duration<float>{currentChannel->PositionInSeconds()};
        SubtitlePlayers[i]->UpdateElapsedTime(
            std::chrono::duration_cast<Video::Clock::Microseconds>(
                durationSec));
      }
    }
  }
}

void AudioSubtitlesRender() {
  for (auto& subtitlePlayer : SubtitlePlayers) {
    if (subtitlePlayer) subtitlePlayer->Render();
  }
}

}  // namespace Audio
}  // namespace Impacto