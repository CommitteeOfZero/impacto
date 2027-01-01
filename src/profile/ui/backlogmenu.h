#pragma once

#include "../../ui/ui.h"
#include "../../spritesheet.h"
#include <magic_enum/magic_enum.hpp>
#include "../profilebase.h"

namespace Impacto {
namespace Profile {
class BacklogMenu : public ProfileBase<BacklogMenu> {
 public:
  enum class BacklogMenuType : int {
    None,
    MO6TW,
    CHLCC,
    CC,
  };
  enum class EntryHighlightLocationType : int {
    None,
    BottomLeftOfEntry,
    TopLineLeftOfScreen,
    AllLinesLeftOfScreen,
  };

  BacklogMenuType Type = BacklogMenuType::None;
  EntryHighlightLocationType EntryHighlightLocation =
      EntryHighlightLocationType::None;

  Sprite BacklogBackground;
  Sprite EntryHighlight;
  Sprite VoiceIcon;
  Sprite ScrollbarTrack;
  Sprite ScrollbarThumb;

  size_t MaxEntryCount{};

  float EntryYPadding{};
  glm::vec2 EntriesStart{};
  glm::vec2 EntryHighlightOffset{};
  float EntryHighlightPadding{};
  glm::vec2 VoiceIconOffset{};
  glm::vec2 ScrollbarPosition{};
  float ScrollbarThumbLength{};
  RectF RenderingBounds;
  RectF HoverBounds;

  float FadeInDuration{};
  float FadeOutDuration{};

  float ScrollingSpeed{};
  float PageUpDownHeight{};

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto