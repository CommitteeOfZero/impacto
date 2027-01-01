#pragma once

#include "subtitle.h"
#include "profilebase.h"

namespace Impacto::Profile {
class Patch : public ProfileBase<Patch> {
 public:
  enum class DateFormatType : uint8_t {
    DMY,
    MDY,
    YMD,
  };

  struct DateFormatDef {
    DateFormatDef(DateFormatType sel) : Sel(sel) {}
    std::string_view FormattedString() const {
      switch (Sel) {
        case DateFormatType::DMY:
          return "{:%d/%m/%y}";
        case DateFormatType::MDY:
          return "{:%m/%d/%y}";
        case DateFormatType::YMD:
        default:
          return "{:%y/%m/%d}";
      }
    }
    DateFormatType Sel;
  };

  char const* PatchProfile{};
  DateFormatDef DateFormat = DateFormatType::YMD;
  bool HasScriptedExitLogic = false;
  bool HasDelusionMouseSupport = false;
  bool UniversalButtonIcons = false;

  void ConfigureImpl();
};
}  // namespace Impacto::Profile