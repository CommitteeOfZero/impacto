#pragma once

#include "../../data/savesystem.h"
#include <string>
#include <optional>
#include "../profilebase.h"

namespace Impacto {
namespace Profile {
class SaveSystem : public ProfileBase<SaveSystem> {
 public:
  static int constexpr MaxAlbumEntries = 200;
  static int constexpr MaxAlbumSubEntries = 15;
  static int constexpr MaxCGSprites = 4;

  struct LineRange {
    size_t ScriptId;
    size_t StartLineId;
    size_t EndLineId;

    size_t EquivalentLineRangesIdx = 0;

    bool Intersects(const LineRange& other) const {
      return ScriptId == other.ScriptId &&
             !(other.EndLineId < StartLineId || EndLineId < other.StartLineId);
    }
  };

  Impacto::SaveSystem::SaveDataType Type =
      Impacto::SaveSystem::SaveDataType::None;

  // used for split save files of LCC DP
  std::optional<std::string> SystemDataPath;
  std::optional<std::string> QuickDataPath;

  std::string SaveFilePath;
  std::optional<std::string> ThumbnailFilePath;
  std::vector<uint32_t> StoryScriptIDs;
  std::vector<Impacto::SaveSystem::ScriptMessageDataPair> ScriptMessageData;
  uint16_t AlbumEvData[MaxAlbumEntries][MaxAlbumSubEntries]{};
  uint16_t AlbumData[MaxAlbumEntries][MaxAlbumSubEntries][MaxCGSprites]{};

  struct AddedLinesDataStruct {
    size_t BitFieldOffset;
    size_t AddedLinesPerScript;
  };
  std::optional<AddedLinesDataStruct> AddedLinesData;

  void ConfigureImpl();

  std::vector<std::pair<size_t, size_t>> GetEquivalentLines(
      size_t scriptId, size_t lineId) const;

 private:
  // EquivalentRanges holds all equivalent classes between ranges.
  // ScriptRanges allows one to fetch all equivalent classes pertaining to an
  // individual script ID, for faster lookups.
  std::vector<std::vector<LineRange>> EquivalentLineRanges;
  std::map<size_t, std::vector<LineRange>> ScriptLineRanges;
};
}  // namespace Profile
}  // namespace Impacto