#include "savesystem_ps4.h"

#include "../../io/stream.h"
#include "../../io/physicalfilestream.h"
#include "../../mem.h"
#include "../../vm/vm.h"
#include "../../profile/data/savesystem.h"
#include "../../profile/scriptvars.h"
#include "../../profile/vm.h"
#include "../../renderer/renderer.h"
#include "../../profile/configsystem.h"
#include "../../effects/wave.h"
#include "../../audio/audiosystem.h"

#include "mapsystem.h"
#include "yesnotrigger.h"

#include <cstdint>
#include <ctime>
#include <system_error>
#include <ranges>

namespace Impacto {
namespace CCLCC_PS4 {

using namespace Impacto::Vm;
using namespace Impacto::Effects;
using namespace Impacto::Profile::ScriptVars;
using namespace Impacto::Profile::ConfigSystem;

static constexpr CCLCC::SaveLayout Ps4Layout{
    .ConfigOffset = 0x8AC,
    .VoiceOffset = 0x8BE,
    .SkipVoiceOffset = 0x901,
    .AdvanceTextOffset = 0x905,
    .QuickSortedIdOffset = 0xBCE,
    .QuickSortedIdIsLoaded = true,
    .EVFlagsOffset = 0xC0E,
    .BgmFlagsOffset = 0xCA4,
    .MessageFlagsOffset = 0xD6C,
    .ExtraDataOffset = 0x347C,

    .SysFlagWorkDst1 = 100,
    .SysFlagWorkDst2 = 460,
    .SysScrWorkDst1 = 1600,
    .SysScrWorkLen1 = 400,
    .FlagWork2Src = 300,

    .MainThreadOffset = 0x3958,
    .MainThreadBufIdOffset = 0x39bc,
    .WaveOffset = 0x3A04,
    .MapLoadOffset = 0x3EC0,
    .ThumbnailPadding = 0xA14,

    .ThumbnailWidth = 240,
    .ThumbnailHeight = 135,
};

SaveError SaveSystem::CheckSaveFile() const {
  std::error_code ec;

  IoError existsState = Io::PathExists(Profile::SaveSystem::Get().SaveFilePath);
  if (existsState == IoError_NotFound) {
    return SaveError::NotFound;
  } else if (existsState == IoError_Fail) {
    ImpLog(LogLevel::Error, LogChannel::IO,
           "Failed to check if save file exists, error: \"{:s}\"\n",
           ec.message());
    return SaveError::Failed;
  }

  auto saveFileSize = Io::GetFileSize(Profile::SaveSystem::Get().SaveFilePath);
  if (saveFileSize == IoError_Fail) {
    ImpLog(LogLevel::Error, LogChannel::IO,
           "Failed to get save file size, error: \"{:s}\"\n", ec.message());
    return SaveError::Failed;
  } else if (saveFileSize != SaveFileSize) {
    return SaveError::Corrupted;
  }

  Io::FilePermissionsFlags perms;
  IoError permsState =
      Io::GetFilePermissions(Profile::SaveSystem::Get().SaveFilePath, perms);
  using enum Io::FilePermissionsFlags;
  if (permsState == IoError_Fail) {
    ImpLog(LogLevel::Error, LogChannel::IO,
           "Failed to get save file permissions, error: \"{:s}\"\n",
           ec.message());
    return SaveError::Failed;
  } else if ((perms & owner_read) == none || (perms & owner_write) == none) {
    return SaveError::WrongUser;
  }

  return SaveError::OK;
}

void SaveSystem::LoadEntry(SaveType type, int id) {
  if (!WorkingSaveEntry) {
    ImpLog(LogLevel::Error, LogChannel::IO,
           "Failed to load save memory: no working save\n");
    return;
  }
  WorkingSaveEntry =
      std::make_unique<SaveFileEntry>(*GetSaveEntry<SaveFileEntry>(type, id));
}

SaveError SaveSystem::MountSaveFile(std::vector<QueuedTexture>& textures) {
  Io::Stream* stream;
  IoError err = Io::PhysicalFileStream::Create(
      Profile::SaveSystem::Get().SaveFilePath, &stream);
  switch (err) {
    case IoError_NotFound:
      return SaveError::NotFound;
    case IoError_Fail:
    case IoError_Eof:
      return SaveError::Corrupted;
    case IoError_OK:
      break;
  };
  const RectF viewport = Window->GetViewport();
  WorkingSaveEntry = std::make_unique<SaveFileEntry>(SaveFileEntry{});
  WorkingSaveThumbnail.Sheet = SpriteSheet(viewport.Width, viewport.Height);
  WorkingSaveThumbnail.Bounds.SetSize(viewport.GetSize());

  QueuedTexture txt{
      .Id = std::ref(WorkingSaveThumbnail.Sheet.Texture),
  };
  txt.Tex.LoadSolidColor((int)WorkingSaveThumbnail.Bounds.Width,
                         (int)WorkingSaveThumbnail.Bounds.Height, 0x000000);
  textures.push_back(txt);

  Io::ReadArrayLE<uint8_t>(SystemData.data(), stream, SystemData.size());
  /*
  uint32_t systemSaveChecksum =
      CalculateChecksum(std::span(SystemData).subspan(4));
  */

  int lockedQuickSaveSlots = 0;
  textures.reserve(MaxSaveEntries * 2);
  for (auto& entryArray : {FullSaveEntries, QuickSaveEntries}) {
    SaveType saveType =
        (entryArray == QuickSaveEntries) ? SaveType::Quick : SaveType::Full;
    [[maybe_unused]] int64_t saveDataPos = stream->Position;
    for (int i = 0; i < MaxSaveEntries; i++) {
      assert(stream->Position - saveDataPos ==
             static_cast<int>(SaveEntrySize) * i);
      entryArray[i] = new SaveFileEntry();

      std::array<uint8_t, SaveEntrySize> entrySlotBuf;
      Io::ReadArrayLE<uint8_t>(entrySlotBuf.data(), stream,
                               entrySlotBuf.size());
      Io::MemoryStream saveEntryDataStream(entrySlotBuf.data(),
                                           entrySlotBuf.size(), false);

      QueuedTexture tex{
          .Id = std::ref(entryArray[i]->SaveThumbnail.Sheet.Texture),
      };
      LoadEntryBuffer(saveEntryDataStream,
                      static_cast<SaveFileEntry&>(*entryArray[i]), saveType,
                      tex.Tex);
      if (saveType == SaveType::Quick) {
        lockedQuickSaveSlots +=
            static_cast<SaveFileEntry&>(*entryArray[i]).Flags & WriteProtect;
      }
      textures.push_back(tex);

      // Todo, validate checksum?
    }
  }
  SetLockedQuickSaveCount(lockedQuickSaveSlots);
  SetFlag(SF_SAVEALLPROTECTED, LockedQuickSaveCount == MaxSaveEntries);

  delete stream;
  return SaveError::OK;
}

SaveError SaveSystem::WriteSaveFile() {
  using CF = Io::PhysicalFileStream::CreateFlagsMode;
  Io::Stream* stream;
  IoError err = Io::PhysicalFileStream::Create(
      Profile::SaveSystem::Get().SaveFilePath, &stream,
      CF::CREATE | CF::CREATE_DIRS | CF::WRITE);
  if (err != IoError_OK) {
    ImpLog(LogLevel::Error, LogChannel::IO,
           "Failed to open save file for writing\n");
    return SaveError::Failed;
  }

  stream->Seek(0, SEEK_SET);
  Io::MemoryStream systemSaveStream =
      Io::MemoryStream(SystemData.data(), SystemData.size(), false);
  uint32_t systemChecksum = CalculateChecksum(std::span(SystemData).subspan(4));
  systemSaveStream.Seek(0, SEEK_SET);
  Io::WriteLE<uint16_t>(&systemSaveStream, systemChecksum >> 16);
  Io::WriteLE<uint16_t>(&systemSaveStream, systemChecksum & 0xFFFF);
  Io::WriteArrayLE<uint8_t>(SystemData.data(), stream, SystemData.size());
  // End system data
  for (auto* entryArray : {FullSaveEntries, QuickSaveEntries}) {
    SaveType saveType =
        (entryArray == QuickSaveEntries) ? SaveType::Quick : SaveType::Full;
    [[maybe_unused]] int64_t saveDataPos = stream->Position;
    for (int i = 0; i < MaxSaveEntries; i++) {
      SaveFileEntry* entry = (SaveFileEntry*)entryArray[i];
      if (entry == nullptr || entry->Status == 0) {
        Io::WriteLE<uint8_t>(stream, 0, SaveEntrySize);
      } else {
        assert(stream->Position - saveDataPos ==
               static_cast<int>(SaveEntrySize) * i);
        std::array<uint8_t, SaveEntrySize> entrySlotBuf{};
        Io::MemoryStream saveEntryMemoryStream(entrySlotBuf.data(),
                                               entrySlotBuf.size(), false);
        SaveEntryBuffer(saveEntryMemoryStream, *entry, saveType);
        uint32_t entryCheckSum = CalculateChecksum(
            std::span(entrySlotBuf).subspan(6, 23029 * 2), 18198, 5250, false);
        saveEntryMemoryStream.Seek(2, SEEK_SET);
        Io::WriteLE<uint16_t>(&saveEntryMemoryStream, entryCheckSum >> 16);
        Io::WriteLE<uint16_t>(&saveEntryMemoryStream, entryCheckSum & 0xFFFF);
        Io::WriteArrayLE<uint8_t>(entrySlotBuf.data(), stream,
                                  entrySlotBuf.size());
      }
    }
  }
  delete stream;
  return SaveError::OK;
}

const CCLCC::SaveLayout& SaveSystem::GetSaveLayout() const { return Ps4Layout; }

void SaveSystem::InitSaveSlots() {
  std::for_each_n(QuickSaveEntries, MaxSaveEntries,
                  [](auto& ptr) { ptr = new SaveFileEntry(); });
  std::for_each_n(FullSaveEntries, MaxSaveEntries,
                  [](auto& ptr) { ptr = new SaveFileEntry(); });
  WorkingSaveEntry = std::make_unique<SaveFileEntry>(SaveFileEntry{});
}

void SaveSystem::ReadWorkScriptData(Io::MemoryStream& stream,
                                    CCLCC::SaveFileEntry& entry) {
  SaveFileEntry* localEntry = static_cast<SaveFileEntry*>(&entry);
  Io::ReadArrayLE<uint8_t>(localEntry->FlagWorkScript1.data(), &stream,
                           localEntry->FlagWorkScript1.size());
  assert(stream.Position == 178);
  Io::ReadArrayLE<uint8_t>(localEntry->FlagWorkScript2.data(), &stream,
                           localEntry->FlagWorkScript2.size());
  Io::ReadLE<uint16_t>(&stream);
  assert(stream.Position == 280);
  Io::ReadArrayLE<int>(localEntry->ScrWorkScript1.data(), &stream,
                       localEntry->ScrWorkScript1.size());
  assert(stream.Position == 2680);
  Io::ReadArrayLE<int>(localEntry->ScrWorkScript2.data(), &stream,
                       localEntry->ScrWorkScript2.size());
}

void SaveSystem::WriteWorkScriptData(Io::MemoryStream& stream,
                                     CCLCC::SaveFileEntry& entry) {
  SaveFileEntry* localEntry = static_cast<SaveFileEntry*>(&entry);
  Io::WriteArrayLE<uint8_t>(localEntry->FlagWorkScript1.data(), &stream,
                            localEntry->FlagWorkScript1.size());
  assert(stream.Position == 178);
  Io::WriteArrayLE<uint8_t>(localEntry->FlagWorkScript2.data(), &stream,
                            localEntry->FlagWorkScript2.size());
  Io::WriteLE<uint16_t>(&stream, 0);
  assert(stream.Position == 280);
  Io::WriteArrayLE<int>(localEntry->ScrWorkScript1.data(), &stream,
                        localEntry->ScrWorkScript1.size());
  assert(stream.Position == 2680);
  Io::WriteArrayLE<int>(localEntry->ScrWorkScript2.data(), &stream,
                        localEntry->ScrWorkScript2.size());
}

void SaveSystem::WriteWaveData(Io::MemoryStream& stream,
                               CCLCC::SaveFileEntry& entry) {
  SaveFileEntry* localEntry = static_cast<SaveFileEntry*>(&entry);
  Io::WriteArrayLE<int>(localEntry->WaveData.data(), &stream,
                        localEntry->WaveData.size());
};

void SaveSystem::ReadWaveData(Io::MemoryStream& stream,
                              CCLCC::SaveFileEntry& entry) {
  SaveFileEntry* localEntry = static_cast<SaveFileEntry*>(&entry);
  Io::ReadArrayLE<int>(localEntry->WaveData.data(), &stream,
                       localEntry->WaveData.size());
};

void SaveSystem::WriteBGMFlags(Io::MemoryStream& stream) {
  Io::WriteArrayLE<uint8_t>(BGMFlags.data(), &stream, 200);
}
void SaveSystem::ReadBGMFlags(Io::MemoryStream& stream) {
  Io::ReadArrayLE<uint8_t>(BGMFlags.data(), &stream, 200);
}

void SaveSystem::LoadScrWork() {
  ScrWork[SW_SVSENO] = ScrWork[SW_SEREQNO];
  ScrWork[SW_SVSENO + 1] = ScrWork[SW_SEREQNO + 1];
  ScrWork[SW_SVSENO + 2] = ScrWork[SW_SEREQNO + 2];
  ScrWork[SW_SVBGMNO] = ScrWork[SW_BGMREQNO];
  ScrWork[SW_SVBGM2NO] = ScrWork[SW_BGMREQNO2];
  ScrWork[SW_SVSCRNO1] = ScrWork[SW_SCRIPTNO2];
  ScrWork[SW_SVSCRNO2] = ScrWork[SW_SCRIPTNO3];
  ScrWork[SW_SVSCRNO3] = ScrWork[SW_SCRIPTNO4];
  ScrWork[SW_SVSCRNO4] = ScrWork[SW_SCRIPTNO5];
  for (int i = 0; i < 8; i++) {
    ScrWork[SW_SVBGNO1 + i] =
        ScrWork[SW_BG1NO + i * Profile::Vm::Get().ScrWorkBgStructSize];
    ScrWork[SW_SVCHANO1 + i] =
        ScrWork[SW_CHA1NO + i * Profile::Vm::Get().ScrWorkChaStructSize];
  }
}
void SaveSystem::UpdateWorkingSaveEntry(CCLCC::SaveFileEntry* entry) {
  *dynamic_cast<SaveFileEntry*>(entry) =
      *dynamic_cast<SaveFileEntry*>(WorkingSaveEntry.get());
}

}  // namespace CCLCC_PS4
}  // namespace Impacto