#pragma once

#include <magic_enum/magic_enum_containers.hpp>

#include "../util.h"
#include "../spritesheet.h"
#include "../text/fonts/font.h"
#include "../hud/waiticondisplay.h"
#include "../hud/autoicondisplay.h"
#include "../hud/skipicondisplay.h"
#include "../hud/dialoguebox.h"
#include "../spriteanimation.h"

#include "../text/textpage.h"
#include "profilebase.h"

namespace Impacto::Profile {

enum class TextModeInfoFieldFlags : uint32_t {
  None = 0,
  DisplayMode = 1 << 0,
  WindowId = 1 << 1,
  WindowPos = 1 << 2,
  NameDispMode = 1 << 3,
  MaxNameWidth = 1 << 4,
  NamePos = 1 << 5,
  NameGlyphSize = 1 << 6,
  MaxLineWidth = 1 << 7,
  WaitIconDispMode = 1 << 8,
  WaitIconPos = 1 << 9,
  TextGlyphSize = 1 << 10,
  RubyGlyphSize = 1 << 11,
  LineSpacing = 1 << 12,
  RubyLineSpacing = 1 << 13,
  AlwaysAddRubySpacing = 1 << 14,
  LinefeedSpacing = 1 << 15,
  NameAlignment = 1 << 16,
  UseNameLengthL = 1 << 17,
  NameLengthL = 1 << 18,
  All = 0xFFFFFFFF,
};
}  // namespace Impacto::Profile

namespace magic_enum::customize {
template <>
struct enum_range<Impacto::Profile::TextModeInfoFieldFlags> {
  constexpr static bool is_flags = true;
};
}  // namespace magic_enum::customize

namespace Impacto::Profile {
class Dialogue : public ProfileBase<Dialogue> {
 public:
  using TextModeInfoFieldFlags = Profile::TextModeInfoFieldFlags;

  static constexpr uint32_t NO_NAME = 0xffffffff;

  Sprite ADVBoxSprite;
  glm::vec2 ADVBoxPos{};

  float FadeOutDuration{};
  float FadeInDuration{};

  float TextFadeInDuration = 0.0f;
  float TextFadeOutDuration = 0.0f;

  DialogueBoxType DialogueBoxCurrentType = DialogueBoxType::None;

  float NVLBoxMaxOpacity{};

  enum class NametagType : int {
    None,
    Sprite,
    TwoPiece,
    ThreePiece,
    CHLCC,
    CC,
  };
  size_t REVMessageModeIdx{};
  int REVColor{};
  int REVNameColor{};
  RendererOutlineMode REVOutlineMode = RendererOutlineMode::Full;
  RendererOutlineMode REVNameOutlineMode = RendererOutlineMode::Full;

  size_t TipsMessageModeIdx{};
  int TipsColorIndex = 0;

  size_t SystemMesMessageModeIdx{};

  glm::vec2 KeyWaitIconPos{};
  glm::vec2 WaitIconOffset{};
  Sprite WaitIconSprite;
  float WaitIconAnimationDuration{};
  std::optional<SpriteAnimationDef> WaitIconSpriteAnimationDef;
  std::optional<FixedSpriteAnimationDef> WaitIconFixedSpriteAnimationDef;
  WaitIconType WaitIconCurrentType = WaitIconType::None;
  bool WaitIconDrawableWithoutTextbox = true;

  Sprite AutoIconSprite;
  std::optional<SpriteAnimationDef> AutoIconSpriteAnimationDef;
  std::optional<FixedSpriteAnimationDef> AutoIconFixedSpriteAnimationDef;
  glm::vec2 AutoIconOffset{};
  float AutoIconRotationDuration{};
  AutoIconDisplay::AutoIconType AutoIconCurrentType =
      AutoIconDisplay::AutoIconType::None;

  Sprite SkipIconSprite;
  std::optional<SpriteAnimationDef> SkipIconSpriteAnimationDef;
  std::optional<FixedSpriteAnimationDef> SkipIconFixedSpriteAnimationDef;
  glm::vec2 SkipIconOffset{};
  float SkipIconRotationDuration{};
  SkipIconDisplay::SkipIconType SkipIconCurrentType =
      SkipIconDisplay::SkipIconType::None;

  Sprite AutoSkipArrowsSprite;

  Impacto::Fonts::Font* DialogueFont{};
  float SetFontSizeRatio{};
  float DefaultFontSize{};

  std::vector<DialogueColorPair> ColorTable;

  int MaxPageSize{};
  int PageCount{};

  bool ColorTagIsUint8{};

  bool OldNametagPositioning = false;
  NametagType NametagCurrentType = NametagType::None;

  glm::vec2 NametagPosition{};
  Sprite NametagSprite;
  Sprite NametagLeftSprite;
  Sprite NametagMiddleSprite;
  Sprite NametagRightSprite;
  float NametagMiddleBaseWidth = 0.0f;

  bool HasSpeakerPortraits = false;
  float SpeakerPortraitBaseOffsetX = 250.0f;
  float SpeakerPortraitBaseOffsetY = 600.0f;

  bool HasAutoButton = false;
  Sprite AutoButtonSprite;
  Sprite AutoButtonActiveSprite;
  glm::vec2 AutoButtonPosition{};

  bool HasSkipButton = false;
  Sprite SkipButtonSprite;
  Sprite SkipButtonActiveSprite;
  glm::vec2 SkipButtonPosition{};

  bool HasBacklogButton = false;
  Sprite BacklogButtonSprite;
  Sprite BacklogButtonActiveSprite;
  glm::vec2 BacklogButtonPosition{};

  bool HasMenuButton = false;
  Sprite MenuButtonSprite;
  Sprite MenuButtonActiveSprite;
  glm::vec2 MenuButtonPosition{};
  std::array<magic_enum::containers::bitset<TextModeInfoFieldFlags>,
             TextModesInfo.size()>
      ProfileTextModesInfoFields;

  void ConfigureImpl();

 private:
  void ConfigureNametag();
  void ConfigureWaitIcon();
  void ConfigureTextModesInfo();
};
}  // namespace Impacto::Profile
