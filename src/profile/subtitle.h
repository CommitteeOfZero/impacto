#pragma once
#include <ankerl/unordered_dense.h>
#include <string>
#include <magic_enum/magic_enum.hpp>
#include "game.h"
#include "profilebase.h"

namespace Impacto::Profile {
class Subtitle : public ProfileBase<Subtitle> {
 public:
  enum class SubtitleType : uint8_t {
    None = 0,
    Bitmap,
    Text,
    Ass,
  };

  enum class SubtitleConfigType : uint8_t {
    None = 0,
    Karaoke = 1 << 0,
    Translation = 1 << 1,
    All = Karaoke | Translation,
  };

  friend constexpr SubtitleConfigType operator~(SubtitleConfigType config) {
    return static_cast<SubtitleConfigType>(~to_underlying(config));
  }
  friend constexpr SubtitleConfigType operator|(SubtitleConfigType config,
                                                SubtitleConfigType other) {
    return static_cast<SubtitleConfigType>(to_underlying(config) |
                                           to_underlying(other));
  }
  friend constexpr SubtitleConfigType operator&(SubtitleConfigType config,
                                                SubtitleConfigType other) {
    return static_cast<SubtitleConfigType>(to_underlying(config) &
                                           to_underlying(other));
  }
  friend constexpr SubtitleConfigType operator^(SubtitleConfigType config,
                                                SubtitleConfigType other) {
    return static_cast<SubtitleConfigType>(to_underlying(config) ^
                                           to_underlying(other));
  }
  friend constexpr SubtitleConfigType& operator|=(SubtitleConfigType& config,
                                                  SubtitleConfigType other) {
    config = config | other;
    return config;
  }
  friend constexpr SubtitleConfigType& operator&=(SubtitleConfigType& config,
                                                  SubtitleConfigType other) {
    config = config & other;
    return config;
  }
  friend constexpr SubtitleConfigType& operator^=(SubtitleConfigType& config,
                                                  SubtitleConfigType other) {
    config = config ^ other;
    return config;
  }

  struct SubtitleTrackFile {
    SubtitleType Type;
    SubtitleConfigType Config;
    std::optional<int> Id;
    std::optional<std::string> Path;
  };

  using SubtitleTrackFiles = std::vector<SubtitleTrackFile>;
  using SubtitleMountMapping =
      ankerl::unordered_dense::map<std::variant<uint32_t, std::string>,
                                   SubtitleTrackFiles>;
  ankerl::unordered_dense::map<std::string, SubtitleMountMapping>
      SubtitleMappings;
  std::vector<std::string> SubtitleFontsDir;

  void ConfigureImpl();
};
}  // namespace Impacto::Profile

template <>
struct magic_enum::customize::enum_range<
    Impacto::Profile::Subtitle::SubtitleConfigType> {
  static constexpr bool is_flags = true;
};