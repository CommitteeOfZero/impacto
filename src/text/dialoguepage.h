#pragma once

#include "textpage.h"
#include "typewritereffect.h"

#include "../profile/scriptvars.h"
#include "../profile/vm.h"

#include "../hud/dialoguebox.h"
#include "../hud/waiticondisplay.h"

#include "../audio/audiostream.h"

namespace Impacto {
enum DialoguePageMode : uint8_t {
  DPM_ADV = 0,
  DPM_NVL = 1,
  DPM_REV = 2,
  DPM_TIPS = 3
};

struct DialoguePage : public TextPage {
  static void Init();

  DialoguePage(int id) : Id(id) {}

  int Id;
  int CurrentVoiceCharacterId = 0;
  int AnimationId = 0;
  int CharacterId = 0;
  std::optional<int> AudioId;
  bool SyncEnabled = false;

  enum class SyncStatusType : uint8_t { Stopped = 0, Waiting, Playing, Hiding };
  friend SyncStatusType& operator++(SyncStatusType& s) {
    s = static_cast<SyncStatusType>((+s + 1) %
                                    magic_enum::enum_count<SyncStatusType>());
    return s;
  }
  SyncStatusType SyncStatus = SyncStatusType::Stopped;

  TypewriterEffect Typewriter;
  Animation FadeAnimation;

  std::vector<ProcessedTextGlyph> Name;
  bool RenderName = false;

  enum class AdvanceMethodType : uint8_t {
    Skip,
    Present,
    PresentClear,
    Present0x18,
    AutoForwardSyncVoice,
    AutoForward,
  };
  AdvanceMethodType AdvanceMethod = AdvanceMethodType::Skip;

  float AutoWaitTime = 0.0f;

  enum class State { Initial, Showing, Hiding, Shown, Hidden };
  State GetState() const;

  DialoguePageMode GetMode() const {
    using namespace Profile::ScriptVars;
    const uint8_t mode = static_cast<uint8_t>(
        ScrWork[SW_MESMODE0 + Profile::Vm::Get().ScrWorkMesStructSize * Id]);
    return *magic_enum::enum_cast<DialoguePageMode>(mode);
  }

  const TextModeInfo& GetTextModeInfo() const {
    return TextModesInfo[GetMode()];
  }

  bool TextIsFullyOpaque() const {
    return std::ranges::all_of(Glyphs, [](const ProcessedTextGlyph& glyph) {
      return glyph.Opacity >= 1.0f;
    });
  }

  void Clear() override;
  void AddString(Vm::Sc3VmThread* ctx,
                 std::optional<int> voiceId = std::nullopt, bool acted = true,
                 int animId = 0, int charId = 0);
  void Update(float dt);
  void UpdateGlyphsFade();

  void Move(glm::vec2 relativePos) override;

  void Render(float alpha, Fonts::RendererOutlineMode outlineMode =
                               Fonts::RendererOutlineMode::Full) override;
  void Hide();
  void Show();

  void PushBacklogEntry();
  void PlayLine();

 protected:
  RectF SetBounds() override;

 private:
  std::unique_ptr<DialogueBox> DialogueBoxInst = DialogueBox::Create(*this);
  std::unique_ptr<WaitIcon> WaitIconInst = WaitIcon::Create(this);

  std::optional<Vm::BufferOffsetContext> CurrentStringAddress;
};

inline std::vector<DialoguePage> DialoguePages;
inline bool SkipModeEnabled = false;
inline bool AutoModeEnabled = false;

inline bool SyncAutoModeEnabled = false;
inline float SyncAutoTime = 0.0f;

enum class MesWinTypeBit : uint8_t {
  UseScrWorkPos = 1 << 0,
  DontAddToBacklog = 1 << 1,
  DisableAutoSave = 1 << 2,
  DontDrawWindow = 1 << 3,
  DisableManualMessageAdvance = 1 << 4,
  DontDrawText = 1 << 5,
  DontSkipIfRead = 1 << 6,
  DontDrawWaitIcon = 1 << 7,
};

}  // namespace Impacto

template <>
struct magic_enum::customize::enum_range<Impacto::MesWinTypeBit> {
  static constexpr bool is_flags = true;
};
