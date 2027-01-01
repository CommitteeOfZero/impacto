#pragma once

#include "../impacto.h"
#include "../vm/vm.h"
#include "profilebase.h"

namespace Impacto {
namespace Profile {
class Vm : public ProfileBase<Vm> {
 public:
  enum class StringUnitEncoding : uint8_t {
    Uint16,
    Uint32,
  };

  uint32_t StartScript{};
  uint32_t StartScriptBuffer{};

  Impacto::Vm::InstructionSet GameInstructionSet =
      Impacto::Vm::InstructionSet::RNE;

  bool UseReturnIds = true;
  bool UseMsbStrings = false;
  bool UseSeparateMsbArchive = false;
  bool RestartMaskUsesThreadAlpha = false;

  int ScrWorkChaStructSize = 0;
  int ScrWorkChaOffsetStructSize = 0;
  int ScrWorkBgStructSize = 0;
  int ScrWorkBgOffsetStructSize = 0;
  int ScrWorkCaptureStructSize = 0;
  int ScrWorkCaptureOffsetStructSize = 0;
  int ScrWorkCaptureEffectInfoStructSize = 0;
  int ScrWorkBgEffStructSize = 0;
  int ScrWorkBgEffOffsetStructSize = 0;
  int ScrWorkMesStructSize = 0;

  int MaxLinkedBgBuffers = 1;
  int SystemScriptBuffer = 1;

  int SpeakerPortraitsScrWorkOffset = 8;

  StringUnitEncoding StringEncodingType = StringUnitEncoding::Uint16;
  uint8_t StringIdSize = 2;

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto