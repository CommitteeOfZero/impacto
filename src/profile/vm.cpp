#include "vm.h"
#include "profile_internal.h"
#include "game.h"

namespace Impacto {
namespace Profile {
namespace Vm {

void Configure() {
  EnsurePushMemberOfType("Vm", LUA_TTABLE);

  StartScript = EnsureGetMember<uint32_t>("StartScript");
  StartScriptBuffer = EnsureGetMember<uint32_t>("StartScriptBuffer");

  GameInstructionSet =
      EnsureGetMember<Impacto::Vm::InstructionSet>("GameInstructionSet");

  UseReturnIds = EnsureGetMember<bool>("UseReturnIds");
  TryGetMember<bool>("UseMsbStrings", UseMsbStrings);
  TryGetMember<bool>("UseSeparateMsbArchive", UseSeparateMsbArchive);
  TryGetMember<bool>("RestartMaskUsesThreadAlpha", RestartMaskUsesThreadAlpha);
  TryGetMember<decltype(StringEncodingType)>("StringEncodingType",
                                             StringEncodingType);
  TryGetMember<uint8_t>("StringIdSize", StringIdSize);

  ScrWorkChaStructSize = EnsureGetMember<int>("ScrWorkChaStructSize");
  ScrWorkChaOffsetStructSize =
      EnsureGetMember<int>("ScrWorkChaOffsetStructSize");
  ScrWorkBgStructSize = EnsureGetMember<int>("ScrWorkBgStructSize");
  ScrWorkBgOffsetStructSize = EnsureGetMember<int>("ScrWorkBgOffsetStructSize");

  if (Profile::Game::Get().ScreenCaptureCount > 0) {
    ScrWorkCaptureEffectInfoStructSize =
        EnsureGetMember<int>("ScrWorkCaptureEffectInfoStructSize");
    TryGetMember<int>("ScrWorkCaptureStructSize", ScrWorkCaptureStructSize);
    TryGetMember<int>("ScrWorkCaptureOffsetStructSize",
                      ScrWorkCaptureOffsetStructSize);
  }

  TryGetMember<int>("ScrWorkBgEffStructSize", ScrWorkBgEffStructSize);
  TryGetMember<int>("ScrWorkBgEffOffsetStructSize",
                    ScrWorkBgEffOffsetStructSize);

  ScrWorkMesStructSize = TryGetMember<int>("ScrWorkMesStructSize").value_or(10);

  TryGetMember<int>("MaxLinkedBgBuffers", MaxLinkedBgBuffers);
  TryGetMember<int>("SystemScriptBuffer", SystemScriptBuffer);

  TryGetMember<int>("SpeakerPortraitsScrWorkOffset",
                    SpeakerPortraitsScrWorkOffset);

  Pop();
}

}  // namespace Vm
}  // namespace Profile
}  // namespace Impacto